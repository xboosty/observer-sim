#pragma once
#include "SimCoreTypes/Contracts.h"

namespace sim {

class IEyes {
public:
  virtual ~IEyes() = default;

  virtual FramePacket CaptureFrame(FrameIndex frame_index) = 0;
  virtual CameraAuditSample GetCameraAuditSample(FrameIndex frame_index) = 0;
};

} // namespace sim
