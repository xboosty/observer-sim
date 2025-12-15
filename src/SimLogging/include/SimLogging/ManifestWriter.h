#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "SimLogging/ManifestTypes.h"
#include "SimCoreTypes/Contracts.h"

namespace sim {

struct ManifestWriteInput {
  std::string schema_version = "1.0.0";

  RunId run_id;
  RunSettings settings;
  BuildInfo build;
  HardwareInfo hw;

  RunState state = RunState::VALID;
  bool termination_occurred = false;
  TerminationInitiator initiator = TerminationInitiator::Unknown;

  std::string invalid_reason;
  std::vector<ReasonCode> reason_codes;

  FrameIndex first = 0;
  FrameIndex last = 0;
  uint64_t count = 0;

  uint64_t frames_total = 0;
  uint64_t hash_mismatch_count = 0;

  std::vector<FrameRecord> per_frame; // must be sorted by frame_index
};

class ManifestWriter {
public:
  static bool WriteRunManifestJson(const std::string& path,
                                  const ManifestWriteInput& in);
};

} // namespace sim
