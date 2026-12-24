#pragma once

// Run the same probes on both type families. The reference formatter
// always uses the standard types of the corresponding precision.
#ifdef CFCPP_EXTENDED
#include <stdfloat>
using Binary32 = std::float32_t;
using Binary64 = std::float64_t;
#else
using Binary32 = float;
using Binary64 = double;
#endif
