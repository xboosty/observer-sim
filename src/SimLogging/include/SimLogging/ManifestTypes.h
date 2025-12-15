#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "SimCoreTypes/Contracts.h"

namespace sim {

struct FrameRecord {
  FrameIndex frame_index = 0;
  TimestampUtc timestamp_utc = 0;

  std::string active_camera_id;
  std::string parent_component_id;
  bool relative_transform_constant = true;

  HexString hash_input_to_perception;
  HexString hash_logged_frame;
  bool hash_match = true;

  std::string perception_status = "DROPPED";
  double perception_latency_ms = 0.0;
  double perception_compute_ms = 0.0;

  std::vector<ReasonCode> violations;
};

} // namespace sim
