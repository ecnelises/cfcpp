#pragma once
#include "ir/ir.hpp"
#include "tools/options.hpp"
namespace cf {
int executeVM(const Options& opt, const ir::Module& m, string entry, bool json);
int emitNative(const Options& options, const vector<ir::Module>& units,
               const vector<string>& objects = {});
} // namespace cf
