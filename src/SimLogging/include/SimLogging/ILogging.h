#pragma once
#include <string>
#include <vector>
#include "SimCoreTypes/Contracts.h"

namespace sim {

class ILogging {
public:
  virtual ~ILogging() = default;

  virtual void BeginRun(const RunId& run_id,
                        const RunSettings& settings,
                        const BuildInfo& build,
                        const HardwareInfo& hw) = 0;

  virtual void EndRun() = 0;

  virtual void SubmitFrameForLogging(const FramePacket& frame,
                                     const HexString& input_to_perception_hash) = 0;

  virtual void SubmitCameraAudit(const CameraAuditSample& sample) = 0;

  virtual bool ReportLoggedFrameHash(FrameIndex frame_index,
                                     const HexString& logged_frame_hash) = 0;

  virtual void MarkInvalid(const std::string& invalid_reason,
                           const std::vector<ReasonCode>& codes) = 0;

  virtual void MarkTerminated(TerminationInitiator initiator,
                              const std::vector<ReasonCode>& codes) = 0;

  virtual RunStatusSnapshot GetRunStatusSnapshot() const = 0;
};

} // namespace sim
