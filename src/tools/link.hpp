#pragma once
#include "ir/ir.hpp"
#include "tools/options.hpp"
namespace cf {
int emitNative(const Options& options, const vector<ir::Module>& units,
               const vector<string>& objects = {});
} // namespace cf
