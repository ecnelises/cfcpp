#pragma once
#include "tools/options.hpp"

namespace cf {
Result<vector<string>> expand_arguments(Options &opt, int argc, char **argv,
                                        int first);
Result<vector<string>> driver_arguments(Options &opt, int argc, char **argv);
Result<void> finish_arguments(Options &opt);
} // namespace cf
