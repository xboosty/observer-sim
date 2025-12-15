#include "Harness/LocalHarness.h"
#include <iostream>

int main() {
  const int rc = sim::RunHarness("output/run_valid", "output/run_terminated");
  if (rc != 0) {
    std::cerr << "Harness failed: " << rc << "\n";
    return rc;
  }
  std::cout << "Harness complete. Manifests written to output/.\n";
  return 0;
}
