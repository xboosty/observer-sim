#pragma once
#include <string>
#include <vector>
#include "SimCoreTypes/ReasonCodes.h"

namespace sim {
std::string ToString(BuildMode m);
std::string ToString(RunState s);
std::string ToString(TerminationInitiator i);
std::string ToString(ReasonCode c);

std::vector<std::string> ToStringVec(const std::vector<ReasonCode>& codes);
} // namespace sim
