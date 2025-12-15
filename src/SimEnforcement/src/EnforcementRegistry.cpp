#include "SimEnforcement/EnforcementRegistry.h"

namespace sim {

void EnforcementRegistry::ValidateStartupOrFail() {
  if (!logging_) {
    // Without logging, we cannot produce manifests; treat as fatal.
    TerminateNow(TerminationInitiator::EnforcementRegistry,
                 {ReasonCode::IN_MANIFEST_WRITE_FAILURE},
                 "Logging not bound");
    return;
  }
}

void EnforcementRegistry::ValidateFrameOrFail(FrameIndex /*frame_index*/,
                                              const CameraAuditSample& audit) {
  if (!logging_) return;
  if (IsTerminal(logging_->GetRunStatusSnapshot().state)) return;

  if (!audit.relative_transform_constant) {
    TerminateNow(TerminationInitiator::CameraGate,
                 {ReasonCode::FP_CAM_RELATIVE_TRANSFORM_DRIFT},
                 "Camera rigid attachment drift detected");
    return;
  }
}

void EnforcementRegistry::TerminateNow(TerminationInitiator initiator,
                                       const std::vector<ReasonCode>& codes,
                                       const std::string& detail) {
  if (logging_) {
    logging_->MarkTerminated(initiator, codes);
    logging_->MarkInvalid(detail, {}); // store detail in invalid_reason if desired
  }
  if (mode_ == BuildMode::MVP_PACKAGED) {
    RequestImmediateExit_();
  }
}

void EnforcementRegistry::MarkInvalid(const std::vector<ReasonCode>& codes,
                                      const std::string& detail) {
  if (!logging_) return;
  if (IsTerminal(logging_->GetRunStatusSnapshot().state)) return;
  logging_->MarkInvalid(detail, codes);
}

RunStatusSnapshot EnforcementRegistry::GetStatus() const {
  if (!logging_) {
    RunStatusSnapshot s;
    s.state = RunState::TERMINATED;
    s.termination_occurred = true;
    s.initiator = TerminationInitiator::EnforcementRegistry;
    s.reason_codes = {ReasonCode::IN_MANIFEST_WRITE_FAILURE};
    return s;
  }
  return logging_->GetRunStatusSnapshot();
}

void EnforcementRegistry::RequestImmediateExit_() {
  // Standalone build: do nothing.
  // Unreal integration: call platform quit/fatal in MVP_PACKAGED.
}

} // namespace sim
