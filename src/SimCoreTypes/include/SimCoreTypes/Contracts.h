#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <optional>

#include "SimCoreTypes/ReasonCodes.h"

namespace sim {

using RunId = std::string;
using FrameIndex = uint64_t;
using TimestampUtc = int64_t;
using HexString = std::string;

struct Transform {
  float pos[3] = {0,0,0};
  float rot_quat[4] = {0,0,0,1};
};

struct AllowedSensorMetadata {
  RunId run_id;
  FrameIndex frame_index = 0;
  TimestampUtc timestamp_utc = 0;

  uint32_t width = 1920;
  uint32_t height = 1080;
  float fov_h_deg = 90.0f;

  Transform camera_pose_world;

  bool auto_exposure_enabled = true;
  float exposure_value = 0.0f;
};

struct ColorFrameHandle {
  uint64_t opaque_id = 0;
};

struct FramePacket {
  AllowedSensorMetadata meta;
  ColorFrameHandle color;
};

struct CameraAuditSample {
  RunId run_id;
  FrameIndex frame_index = 0;
  std::string active_camera_id;
  std::string parent_component_id;
  bool relative_transform_constant = true;
};

struct RunSettings {
  uint32_t width = 1920;
  uint32_t height = 1080;
  float fov_h_deg = 90.0f;

  std::string frame_hash_algorithm = "XXH3_128";
  BuildMode build_mode = BuildMode::MVP_PACKAGED;
};

struct BuildInfo {
  BuildMode mode = BuildMode::MVP_PACKAGED;
  std::string git_commit = "dev";
  std::string build_timestamp_utc = "dev";
  std::string engine_version = "standalone";
};

struct HardwareInfo {
  std::string gpu = "unknown";
  std::string cpu = "unknown";
  uint32_t ram_gb = 0;
  std::string gpu_driver_version = "unknown";
};

struct RunStatusSnapshot {
  RunId run_id;
  RunState state = RunState::VALID;
  std::vector<ReasonCode> reason_codes;
  bool termination_occurred = false;
  TerminationInitiator initiator = TerminationInitiator::Unknown;
};

inline bool IsTerminal(RunState s) { return s == RunState::TERMINATED; }

} // namespace sim
