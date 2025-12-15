#include "SimLogging/SimLogging.h"
#include "SimLogging/ManifestWriter.h"
#include "SimCoreTypes/Stringify.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

namespace sim {

SimLogging::SimLogging(std::string output_dir)
  : output_dir_(std::move(output_dir)) {}

void SimLogging::BeginRun(const RunId& run_id,
                          const RunSettings& settings,
                          const BuildInfo& build,
                          const HardwareInfo& hw) {
  run_id_ = run_id;
  settings_ = settings;
  build_ = build;
  hw_ = hw;

  state_ = RunState::VALID;
  termination_occurred_ = false;
  termination_initiator_ = TerminationInitiator::Unknown;
  invalid_reason_.clear();
  reason_codes_.clear();
  input_hash_by_frame_.clear();
  frames_.clear();
  hash_mismatch_count_ = 0;

  fs::create_directories(output_dir_);
  manifest_path_ = (fs::path(output_dir_) / "run_manifest.json").string();
}

void SimLogging::EndRun() {
  WriteManifestBestEffort_();
}

void SimLogging::SubmitFrameForLogging(const FramePacket& frame,
                                       const HexString& input_to_perception_hash) {
  input_hash_by_frame_[frame.meta.frame_index] = input_to_perception_hash;

  auto& rec = frames_[frame.meta.frame_index];
  rec.frame_index = frame.meta.frame_index;
  rec.timestamp_utc = frame.meta.timestamp_utc;
  rec.hash_input_to_perception = input_to_perception_hash;

  // In bring-up: Perception not wired -> keep DROPPED, 0 latency
}

void SimLogging::SubmitCameraAudit(const CameraAuditSample& sample) {
  auto& rec = frames_[sample.frame_index];
  rec.frame_index = sample.frame_index;
  rec.active_camera_id = sample.active_camera_id;
  rec.parent_component_id = sample.parent_component_id;
  rec.relative_transform_constant = sample.relative_transform_constant;

  if (!sample.relative_transform_constant) {
    rec.violations.push_back(ReasonCode::FP_CAM_RELATIVE_TRANSFORM_DRIFT);
  }
}

bool SimLogging::ReportLoggedFrameHash(FrameIndex frame_index,
                                       const HexString& logged_frame_hash) {
  const auto it = input_hash_by_frame_.find(frame_index);
  if (it == input_hash_by_frame_.end()) {
    TransitionToInvalid_("Missing input hash for frame", {ReasonCode::IN_FRAME_INDEX_GAP});
    return true;
  }

  const HexString& input_hash = it->second;
  const bool match = (input_hash == logged_frame_hash);

  auto& rec = frames_[frame_index];
  rec.frame_index = frame_index;
  rec.hash_logged_frame = logged_frame_hash;
  rec.hash_match = match;

  if (!match) {
    hash_mismatch_count_ += 1;
    rec.violations.push_back(ReasonCode::IN_HASH_MISMATCH);
    TransitionToTerminated_(TerminationInitiator::HashGate, {ReasonCode::IN_HASH_MISMATCH});
    invalid_reason_ = "Hash mismatch detected: input_to_perception != logged_frame";
    WriteManifestBestEffort_();
    return false;
  }
  return true;
}

void SimLogging::MarkInvalid(const std::string& invalid_reason,
                             const std::vector<ReasonCode>& codes) {
  if (IsTerminal(state_)) return;
  TransitionToInvalid_(invalid_reason, codes);
}

void SimLogging::MarkTerminated(TerminationInitiator initiator,
                                const std::vector<ReasonCode>& codes) {
  TransitionToTerminated_(initiator, codes);
  WriteManifestBestEffort_();
}

RunStatusSnapshot SimLogging::GetRunStatusSnapshot() const {
  RunStatusSnapshot s;
  s.run_id = run_id_;
  s.state = state_;
  s.reason_codes = reason_codes_;
  s.termination_occurred = termination_occurred_;
  s.initiator = termination_initiator_;
  return s;
}

void SimLogging::AddReasonCodes_(const std::vector<ReasonCode>& codes) {
  for (auto c : codes) {
    bool exists = false;
    for (auto e : reason_codes_) {
      if (e == c) { exists = true; break; }
    }
    if (!exists) reason_codes_.push_back(c);
  }
}

void SimLogging::TransitionToInvalid_(const std::string& reason,
                                      const std::vector<ReasonCode>& codes) {
  if (IsTerminal(state_)) return;
  state_ = RunState::INVALID;
  if (!reason.empty()) invalid_reason_ = reason;
  AddReasonCodes_(codes);
}

void SimLogging::TransitionToTerminated_(TerminationInitiator initiator,
                                         const std::vector<ReasonCode>& codes) {
  if (!IsTerminal(state_)) {
    state_ = RunState::TERMINATED;
    termination_occurred_ = true;
    termination_initiator_ = initiator;
  }
  AddReasonCodes_(codes);
}

void SimLogging::WriteManifestBestEffort_() {
  // Build a sorted per_frame array
  std::vector<FrameRecord> per;
  per.reserve(frames_.size());
  for (const auto& kv : frames_) per.push_back(kv.second);

  std::sort(per.begin(), per.end(), [](const FrameRecord& a, const FrameRecord& b){
    return a.frame_index < b.frame_index;
  });

  ManifestWriteInput in;
  in.run_id = run_id_;
  in.settings = settings_;
  in.build = build_;
  in.hw = hw_;
  in.state = state_;
  in.termination_occurred = termination_occurred_;
  in.initiator = termination_initiator_;
  in.invalid_reason = invalid_reason_;
  in.reason_codes = reason_codes_;

  in.frames_total = static_cast<uint64_t>(per.size());
  in.hash_mismatch_count = hash_mismatch_count_;
  in.count = static_cast<uint64_t>(per.size());
  in.per_frame = per;

  if (!per.empty()) {
    in.first = per.front().frame_index;
    in.last = per.back().frame_index;
  }

  const bool ok = ManifestWriter::WriteRunManifestJson(manifest_path_, in);
  if (!ok && !IsTerminal(state_)) {
    TransitionToInvalid_("Manifest write failure", {ReasonCode::IN_MANIFEST_WRITE_FAILURE});
  }
}

} // namespace sim
