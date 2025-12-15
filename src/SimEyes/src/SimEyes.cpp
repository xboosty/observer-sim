#include "SimEyes/SimEyes.h"

namespace sim {

SimEyes::SimEyes(RunSettings settings) : settings_(std::move(settings)) {}

void SimEyes::SetIds(std::string camera_id, std::string parent_component_id) {
  camera_id_ = std::move(camera_id);
  parent_id_ = std::move(parent_component_id);
}

FramePacket SimEyes::CaptureFrame(FrameIndex frame_index) {
  FramePacket p;
  p.meta.run_id = "RUN"; // harness will overwrite if desired
  p.meta.frame_index = frame_index;
  p.meta.timestamp_utc = NowUtcMicros_();
  p.meta.width = settings_.width;
  p.meta.height = settings_.height;
  p.meta.fov_h_deg = settings_.fov_h_deg;

  // pose stub is identity (allowed in bring-up)
  p.meta.camera_pose_world = Transform{};
  p.color.opaque_id = next_handle_++;
  return p;
}

CameraAuditSample SimEyes::GetCameraAuditSample(FrameIndex frame_index) {
  CameraAuditSample a;
  a.run_id = "RUN";
  a.frame_index = frame_index;
  a.active_camera_id = camera_id_;
  a.parent_component_id = parent_id_;
  a.relative_transform_constant = true; // wired later in Unreal
  return a;
}

TimestampUtc SimEyes::NowUtcMicros_() const {
  // Bring-up deterministic stub
  return 0;
}

} // namespace sim
