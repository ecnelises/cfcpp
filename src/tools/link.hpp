#pragma once
#include "ir/ir.hpp"
#include "tools/options.hpp"
namespace cf {
Result<int> execute_vm(const Options &opt, const ir::Module &m, string entry,
                       bool json);
Result<int> emit_native(const Options &options, const vector<ir::Module> &units,
                        const vector<string> &objects = {});
} // namespace cf
