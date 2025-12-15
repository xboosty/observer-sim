# Observer-Centered Simulation (Core)

This repo contains the engine-agnostic core for:
- SimLogging (manifest + hash gate)
- EnforcementRegistry (termination authority)
- SimEyes (canonical frame + camera audit)

It also includes:
- Canonical CI manifest gate: `ci/ci_check_manifest.py`
- Golden manifests
- A local C++ harness that generates VALID and TERMINATED example runs.

## Quick start

```bash
cmake -S . -B build
cmake --build build -j
./build/observer_sim_harness
python ci/ci_check_manifest.py output/run_valid/run_manifest.json
python ci/ci_check_manifest.py output/run_terminated/run_manifest.json
