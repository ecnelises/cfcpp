#pragma once
#include "ir/ir.hpp"
#include "tools/options.hpp"
namespace cf {
Result<int> execute_vm(const Options &opt, const ir::Module &m, string entry,
                       bool json);
string native_output(const Options &opt, Target target);
Result<string> import_library(const Options &opt, Target target);
Result<int> emit_native(const Options &options, vector<ir::Module> units,
                        const vector<string> &objects = {});
} // namespace cf
