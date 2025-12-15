#include "Harness/LocalHarness.h"
#include "SimLogging/SimLogging.h"
#include "SimEnforcement/EnforcementRegistry.h"
#include "SimEyes/SimEyes.h"
#include "SimCoreTypes/Stringify.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace sim {

static void WriteDummyFrameBytes(const std::string& path, size_t bytes) {
  fs::create_directories(fs::path(path).parent_path());
  std::ofstream f(path, std::ios::binary);
  std::string zero(1024, '\0');
  size_t written = 0;
  while (written < bytes) {
    const size_t chunk = std::min<size_t>(zero.size(), bytes - written);
    f.write(zero.data(), static_cast<std::streamsize>(chunk));
    written += chunk;
  }
}

int RunHarness(const std::string& out_valid_dir,
               const std::string& out_terminated_dir) {
  const RunSettings settings{};
  const BuildInfo build{};
  const HardwareInfo hw{};

  // ---------- VALID run ----------
  {
    fs::remove_all(out_valid_dir);
    fs::create_directories(out_valid_dir);

    SimLogging logging(out_valid_dir);
    logging.BeginRun("RUN_VALID", settings, build, hw);

    EnforcementRegistry enforcement(BuildMode::MVP_PACKAGED);
    enforcement.BindLogging(&logging);
    enforcement.ValidateStartupOrFail();

    SimEyes eyes(settings);
    eyes.SetIds("Cam_FP_01", "HeadAnchor_01");

    const size_t frame_bytes = static_cast<size_t>(settings.width) * settings.height * 4;

    for (FrameIndex fi = 0; fi < 10; ++fi) {
      auto audit = eyes.GetCameraAuditSample(fi);
      logging.SubmitCameraAudit(audit);

      auto frame = eyes.CaptureFrame(fi);

      // Write dummy bytes
      const std::string frame_path = (fs::path(out_valid_dir) / "frames" /
        ("frame_" + std::string(fi < 10 ? "00000" : "0000") + std::to_string(fi) + ".bin")).string();
      // Keep simple naming for bring-up:
      const std::string frame_path2 = (fs::path(out_valid_dir) / "frames" /
        ("frame_" + (fi < 10 ? "00000" : "0000") + std::to_string(fi) + ".bin")).string();
      (void)frame_path; // unused
      WriteDummyFrameBytes(frame_path2, frame_bytes);

      // Use deterministic fake hashes (string equality is what matters for gates)
      const HexString input_hash = "H" + std::to_string(fi);
      logging.SubmitFrameForLogging(frame, input_hash);

      const HexString logged_hash = "H" + std::to_string(fi);
      const bool ok = logging.ReportLoggedFrameHash(fi, logged_hash);
      if (!ok) break;

      enforcement.ValidateFrameOrFail(fi, audit);
      if (IsTerminal(logging.GetRunStatusSnapshot().state)) break;
    }

    logging.EndRun();
  }

  // ---------- TERMINATED run (hash mismatch) ----------
  {
    fs::remove_all(out_terminated_dir);
    fs::create_directories(out_terminated_dir);

    SimLogging logging(out_terminated_dir);
    logging.BeginRun("RUN_TERMINATED", settings, build, hw);

    EnforcementRegistry enforcement(BuildMode::MVP_PACKAGED);
    enforcement.BindLogging(&logging);
    enforcement.ValidateStartupOrFail();

    SimEyes eyes(settings);
    eyes.SetIds("Cam_FP_01", "HeadAnchor_01");

    const size_t frame_bytes = static_cast<size_t>(settings.width) * settings.height * 4;
    const FrameIndex fi = 0;

    auto audit = eyes.GetCameraAuditSample(fi);
    logging.SubmitCameraAudit(audit);

    auto frame = eyes.CaptureFrame(fi);

    const std::string frame_path = (fs::path(out_terminated_dir) / "frames" / "frame_000000.bin").string();
    WriteDummyFrameBytes(frame_path, frame_bytes);

    logging.SubmitFrameForLogging(frame, "A");         // input hash
    const bool ok = logging.ReportLoggedFrameHash(fi, "B"); // logged hash mismatch -> TERMINATED
    if (!ok) {
      // Enforcement would request exit in Unreal; here we just end.
    }

    logging.EndRun();
  }

  return 0;
}

} // namespace sim
