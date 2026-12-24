#pragma once
#include "base/base.hpp"

namespace cf {
[[nodiscard]] Result<int> spawn(const vector<string> &args,
                                bool verbose = false,
                                string_view omit_env = {});
} // namespace cf
