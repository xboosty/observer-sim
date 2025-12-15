#pragma once
#include "SimEnforcement/IEnforcementRegistry.h"
#include "SimLogging/ILogging.h"

namespace sim {

class EnforcementRegistry final : public IEnforcementRegistry {
public:
  explicit EnforcementRegistry(BuildMode mode) : mode_(mode) {}

  void BindLogging(ILogging* logging) override { logging_ = logging; }

  void ValidateStartupOrFail() override;
  void ValidateFrameOrFail(FrameIndex frame_index,
                           const CameraAuditSample& audit) override;

  void TerminateNow(TerminationInitiator initiator,
                    const std::vector<ReasonCode>& codes,
                    const std::string& detail) override;

  void MarkInvalid(const std::vector<ReasonCode>& codes,
                   const std::string& detail) override;

  RunStatusSnapshot GetStatus() const override;

private:
  BuildMode mode_;
  ILogging* logging_ = nullptr;

  // Engine-specific exit will be wired later; here we just record termination in manifest.
  void RequestImmediateExit_();
};

} // namespace sim
