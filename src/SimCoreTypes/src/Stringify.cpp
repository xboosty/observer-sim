#include "SimCoreTypes/Stringify.h"

namespace sim {

std::string ToString(BuildMode m) {
  return (m == BuildMode::DEV) ? "DEV" : "MVP_PACKAGED";
}

std::string ToString(RunState s) {
  switch (s) {
    case RunState::VALID: return "VALID";
    case RunState::INVALID: return "INVALID";
    case RunState::TERMINATED: return "TERMINATED";
  }
  return "INVALID";
}

std::string ToString(TerminationInitiator i) {
  switch (i) {
    case TerminationInitiator::EnforcementRegistry: return "EnforcementRegistry";
    case TerminationInitiator::LoggingWorker: return "LoggingWorker";
    case TerminationInitiator::CameraGate: return "CameraGate";
    case TerminationInitiator::ForbiddenComponentGate: return "ForbiddenComponentGate";
    case TerminationInitiator::HashGate: return "HashGate";
    case TerminationInitiator::Unknown: return "Unknown";
  }
  return "Unknown";
}

std::string ToString(ReasonCode c) {
  switch (c) {
    case ReasonCode::IN_HASH_MISMATCH: return "IN_HASH_MISMATCH";
    case ReasonCode::IN_FRAME_INDEX_GAP: return "IN_FRAME_INDEX_GAP";
    case ReasonCode::IN_MANIFEST_WRITE_FAILURE: return "IN_MANIFEST_WRITE_FAILURE";
    case ReasonCode::FP_CAM_MULTIPLE_ACTIVE: return "FP_CAM_MULTIPLE_ACTIVE";
    case ReasonCode::FP_CAM_NOT_APPROVED_TYPE: return "FP_CAM_NOT_APPROVED_TYPE";
    case ReasonCode::FP_CAM_NOT_ATTACHED_TO_HEAD: return "FP_CAM_NOT_ATTACHED_TO_HEAD";
    case ReasonCode::FP_CAM_RELATIVE_TRANSFORM_DRIFT: return "FP_CAM_RELATIVE_TRANSFORM_DRIFT";
    case ReasonCode::FP_FORBIDDEN_CAMERA_SPAWNED: return "FP_FORBIDDEN_CAMERA_SPAWNED";
  }
  return "UNKNOWN_REASON";
}

std::vector<std::string> ToStringVec(const std::vector<ReasonCode>& codes) {
  std::vector<std::string> out;
  out.reserve(codes.size());
  for (auto c : codes) out.push_back(ToString(c));
  return out;
}

} // namespace sim
