#pragma once
#include <string>
#include "SimEyes/IEyes.h"

namespace sim {

class SimEyes final : public IEyes {
public:
  explicit SimEyes(RunSettings settings);

  void SetIds(std::string camera_id, std::string parent_component_id);

  FramePacket CaptureFrame(FrameIndex frame_index) override;
  CameraAuditSample GetCameraAuditSample(FrameIndex frame_index) override;

private:
  RunSettings settings_;
  std::string camera_id_ = "Cam_FP_01";
  std::string parent_id_ = "HeadAnchor_01";
  uint64_t next_handle_ = 1;

  TimestampUtc NowUtcMicros_() const;
};

} // namespace sim
