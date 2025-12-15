#pragma once
#include <string>
#include <vector>
#include "SimCoreTypes/Contracts.h"

namespace sim {

class ILogging;

class IEnforcementRegistry {
public:
  virtual ~IEnforcementRegistry() = default;

  virtual void BindLogging(ILogging* logging) = 0;

  virtual void ValidateStartupOrFail() = 0;
  virtual void ValidateFrameOrFail(FrameIndex frame_index,
                                   const CameraAuditSample& audit) = 0;

  virtual void TerminateNow(TerminationInitiator initiator,
                            const std::vector<ReasonCode>& codes,
                            const std::string& detail) = 0;

  virtual void MarkInvalid(const std::vector<ReasonCode>& codes,
                           const std::string& detail) = 0;

  virtual RunStatusSnapshot GetStatus() const = 0;
};

} // namespace sim
