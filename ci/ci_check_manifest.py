#!/usr/bin/env python3
import json
import sys
from pathlib import Path

FAILURES = []

def fail(msg):
  FAILURES.append(msg)

def assert_true(cond, msg):
  if not cond:
    fail(msg)

def assert_eq(a, b, msg):
  if a != b:
    fail(f"{msg} (expected={b}, got={a})")

def load_manifest(path):
  try:
    with open(path, "r", encoding="utf-8") as f:
      return json.load(f)
  except Exception as e:
    fail(f"Failed to load manifest: {e}")
    return None

def check_common(manifest):
  assert_eq(manifest.get("schema_version"), "1.0.0",
            "schema_version must be 1.0.0")

  state = manifest.get("status", {}).get("state")
  assert_true(state in ("VALID", "INVALID", "TERMINATED"),
              f"Invalid status.state: {state}")

  per_frame = manifest.get("per_frame")
  assert_true(isinstance(per_frame, list),
              "per_frame must be an array")

  fi = manifest.get("frame_index", {})
  assert_eq(fi.get("count"), len(per_frame),
            "frame_index.count must equal len(per_frame)")

  expected = fi.get("first")
  for f in per_frame:
    assert_eq(f.get("frame_index"), expected,
              "frame_index sequence broken")
    expected += 1

  for f in per_frame:
    hashes = f.get("hashes", {})
    inp = hashes.get("input_to_perception")
    log = hashes.get("logged_frame")
    match = hashes.get("match")

    assert_true(inp and log,
                "hashes.input_to_perception and logged_frame required")
    assert_eq(match, inp == log,
              f"hashes.match incorrect at frame {f.get('frame_index')}")

    cam = f.get("camera", {})
    assert_true(cam.get("active_camera_id"),
                "camera.active_camera_id required")
    assert_true(cam.get("parent_id"),
                "camera.parent_id required")

def check_valid(manifest):
  status = manifest["status"]
  assert_eq(status["state"], "VALID", "VALID run must have state=VALID")
  assert_true(not status["reason_codes"],
              "VALID run must have empty reason_codes")
  assert_eq(status["termination"]["occurred"], False,
            "VALID run must not be terminated")

  for f in manifest["per_frame"]:
    assert_eq(f["hashes"]["match"], True,
              f"VALID run must not have hash mismatch (frame {f['frame_index']})")
    assert_true(not f.get("violations"),
                f"VALID run must not have violations (frame {f['frame_index']})")
    assert_eq(f["perception"]["status"], "DROPPED",
              "Bring-up VALID run expects perception.status == DROPPED")

def check_terminated(manifest):
  status = manifest["status"]
  assert_eq(status["state"], "TERMINATED",
            "TERMINATED run must have state=TERMINATED")
  assert_eq(status["termination"]["occurred"], True,
            "TERMINATED run must have termination.occurred=true")
  assert_eq(status["termination"]["initiator"], "HashGate",
            "TERMINATED golden must be initiated by HashGate")
  assert_eq(status["reason_codes"], ["IN_HASH_MISMATCH"],
            "TERMINATED golden must have exactly [IN_HASH_MISMATCH]")

  f = manifest["per_frame"][0]
  assert_eq(f["hashes"]["match"], False,
            "TERMINATED golden frame must have hashes.match=false")
  assert_true("IN_HASH_MISMATCH" in f.get("violations", []),
              "TERMINATED frame must list IN_HASH_MISMATCH in violations")

def main():
  if len(sys.argv) != 2:
    print("Usage: ci_check_manifest.py <run_manifest.json>")
    sys.exit(2)

  manifest = load_manifest(Path(sys.argv[1]))
  if not manifest:
    sys.exit(1)

  check_common(manifest)

  state = manifest["status"]["state"]
  if state == "VALID":
    check_valid(manifest)
  elif state == "TERMINATED":
    check_terminated(manifest)

  if FAILURES:
    for f in FAILURES:
      print(f"❌ {f}")
    sys.exit(1)
  else:
    print("✅ Manifest checks passed")
    sys.exit(0)

if __name__ == "__main__":
  main()
