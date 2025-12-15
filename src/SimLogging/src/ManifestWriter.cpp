#include "SimLogging/ManifestWriter.h"
#include "SimCoreTypes/Stringify.h"

#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace sim {

static std::string JsonEscape(const std::string& s) {
  std::ostringstream o;
  for (char c : s) {
    switch (c) {
      case '\"': o << "\\\""; break;
      case '\\': o << "\\\\"; break;
      case '\n': o << "\\n"; break;
      case '\r': o << "\\r"; break;
      case '\t': o << "\\t"; break;
      default: o << c; break;
    }
  }
  return o.str();
}

static void WriteReasonCodes(std::ostream& out, const std::vector<ReasonCode>& codes) {
  out << "[";
  for (size_t i=0; i<codes.size(); ++i) {
    out << "\"" << ToString(codes[i]) << "\"";
    if (i + 1 < codes.size()) out << ",";
  }
  out << "]";
}

static void WritePerFrame(std::ostream& out, const std::vector<FrameRecord>& frames) {
  out << "[";
  for (size_t i=0; i<frames.size(); ++i) {
    const auto& f = frames[i];
    out << "{";
    out << "\"frame_index\":" << f.frame_index << ",";
    out << "\"hashes\":{"
        << "\"input_to_perception\":\"" << JsonEscape(f.hash_input_to_perception) << "\","
        << "\"logged_frame\":\"" << JsonEscape(f.hash_logged_frame) << "\","
        << "\"match\":" << (f.hash_match ? "true" : "false")
        << "},";
    out << "\"camera\":{"
        << "\"active_camera_id\":\"" << JsonEscape(f.active_camera_id) << "\","
        << "\"parent_id\":\"" << JsonEscape(f.parent_component_id) << "\","
        << "\"relative_transform_constant\":" << (f.relative_transform_constant ? "true" : "false")
        << "},";
    out << "\"perception\":{"
        << "\"status\":\"" << JsonEscape(f.perception_status) << "\","
        << "\"latency_ms\":" << f.perception_latency_ms << ","
        << "\"compute_ms\":" << f.perception_compute_ms
        << "},";
    out << "\"violations\":[";
    for (size_t j=0; j<f.violations.size(); ++j) {
      out << "\"" << ToString(f.violations[j]) << "\"";
      if (j + 1 < f.violations.size()) out << ",";
    }
    out << "]";
    out << "}";

    if (i + 1 < frames.size()) out << ",";
  }
  out << "]";
}

bool ManifestWriter::WriteRunManifestJson(const std::string& path,
                                          const ManifestWriteInput& in) {
  try {
    fs::create_directories(fs::path(path).parent_path());
    const std::string tmp = path + ".tmp";

    std::ofstream f(tmp, std::ios::binary);
    if (!f) return false;

    f << "{";
    f << "\"schema_version\":\"" << in.schema_version << "\",";
    f << "\"run_id\":\"" << JsonEscape(in.run_id) << "\",";

    // Build (minimum)
    f << "\"build\":{";
    f << "\"mode\":\"" << ToString(in.build.mode) << "\"";
    f << "},";

    // Settings (minimum)
    f << "\"settings\":{";
    f << "\"baseline_visual\":{"
      << "\"resolution\":{\"w\":" << in.settings.width << ",\"h\":" << in.settings.height << "},"
      << "\"fov_h_deg\":" << in.settings.fov_h_deg
      << "},";
    f << "\"logging\":{"
      << "\"frame_hash_algorithm\":\"" << JsonEscape(in.settings.frame_hash_algorithm) << "\","
      << "\"hash_match_gate\":true"
      << "}";
    f << "},";

    // Status
    f << "\"status\":{";
    f << "\"state\":\"" << ToString(in.state) << "\",";
    f << "\"termination\":{";
    f << "\"occurred\":" << (in.termination_occurred ? "true" : "false") << ",";
    f << "\"termination_timestamp_utc\":null,";
    if (in.termination_occurred) {
      f << "\"initiator\":\"" << ToString(in.initiator) << "\"";
    } else {
      f << "\"initiator\":null";
    }
    f << "},";
    if (in.invalid_reason.empty()) f << "\"invalid_reason\":null,";
    else f << "\"invalid_reason\":\"" << JsonEscape(in.invalid_reason) << "\",";
    f << "\"reason_codes\":";
    WriteReasonCodes(f, in.reason_codes);
    f << "},";

    // Summary metrics (bring-up minimum)
    f << "\"summary_metrics\":{";
    f << "\"integrity\":{"
      << "\"frames_total\":" << in.frames_total << ","
      << "\"hash_mismatch_count\":" << in.hash_mismatch_count
      << "}";
    f << "},";

    // Frame index
    f << "\"frame_index\":{";
    f << "\"first\":" << in.first << ",";
    f << "\"last\":" << in.last << ",";
    f << "\"count\":" << in.count << ",";
    f << "\"dropped_frames_count\":0";
    f << "},";

    // per_frame
    f << "\"per_frame\":";
    WritePerFrame(f, in.per_frame);

    f << "}";

    f.close();
    fs::rename(tmp, path);
    return true;
  } catch (...) {
    return false;
  }
}

} // namespace sim
