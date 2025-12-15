#pragma once
#include <unordered_map>
#include <optional>
#include "SimLogging/ILogging.h"
#include "SimLogging/ManifestTypes.h"

namespace sim {

class SimLogging final : public ILogging {
public:
  explicit SimLogging(std::string output_dir);

  void BeginRun(const RunId& run_id,
                const RunSettings& settings,
                const BuildInfo& build,
                const HardwareInfo& hw) override;

  void EndRun() override;

  void SubmitFrameForLogging(const FramePacket& frame,
                             const HexString& input_to_perception_hash) override;

  void SubmitCameraAudit(const CameraAuditSample& sample) override;

  bool ReportLoggedFrameHash(FrameIndex frame_index,
                             const HexString& logged_frame_hash) override;

  void MarkInvalid(const std::string& invalid_reason,
                   const std::vector<ReasonCode>& codes) override;

  void MarkTerminated(TerminationInitiator initiator,
                      const std::vector<ReasonCode>& codes) override;

  RunStatusSnapshot GetRunStatusSnapshot() const override;

  // Harness helper: set fixed timestamps for determinism (optional)
  void SetTerminationTimestampUtcForTesting(const std::string& ts) { term_ts_override_ = ts; }

private:
  std::string output_dir_;
  std::string manifest_path_;

  RunId run_id_;
  RunSettings settings_;
  BuildInfo build_;
  HardwareInfo hw_;

  RunState state_ = RunState::VALID;
  bool termination_occurred_ = false;
  TerminationInitiator termination_initiator_ = TerminationInitiator::Unknown;

  std::string invalid_reason_;
  std::vector<ReasonCode> reason_codes_;

  std::unordered_map<FrameIndex, HexString> input_hash_by_frame_;
  std::unordered_map<FrameIndex, FrameRecord> frames_;

  uint64_t hash_mismatch_count_ = 0;

  // Optional override to keep golden-like timestamp in TERMINATED example
  std::optional<std::string> term_ts_override_;

  void AddReasonCodes_(const std::vector<ReasonCode>& codes);
  void TransitionToInvalid_(const std::string& reason, const std::vector<ReasonCode>& codes);
  void TransitionToTerminated_(TerminationInitiator initiator, const std::vector<ReasonCode>& codes);

  void WriteManifestBestEffort_();
};

} // namespace sim
