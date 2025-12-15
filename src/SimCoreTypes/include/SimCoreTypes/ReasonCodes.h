#pragma once
#include <string>

namespace sim {

enum class BuildMode { DEV, MVP_PACKAGED };
enum class RunState { VALID, INVALID, TERMINATED };

enum class TerminationInitiator {
  EnforcementRegistry, LoggingWorker, CameraGate,
  ForbiddenComponentGate, HashGate, Unknown
};

enum class ReasonCode {
  IN_HASH_MISMATCH,
  IN_FRAME_INDEX_GAP,
  IN_MANIFEST_WRITE_FAILURE,

  FP_CAM_MULTIPLE_ACTIVE,
  FP_CAM_NOT_APPROVED_TYPE,
  FP_CAM_NOT_ATTACHED_TO_HEAD,
  FP_CAM_RELATIVE_TRANSFORM_DRIFT,
  FP_FORBIDDEN_CAMERA_SPAWNED
};

} // namespace sim
