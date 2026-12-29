#pragma once
#include "ir/ir.hpp"
#include <unordered_set>

namespace cf::ir {
// A client built in a separate object can reach a thread-local object
// through this initialization hook, even without an IR call to it.
inline string thread_init_symbol(string_view object) {
  return "__cf_tls_init_" + hex_bytes(object);
}

// A separately compiled unit must provide all strong external definitions.
// A linked program has a closed set of roots, including its exports and
// runtime callbacks. Both modes report references to external symbols.
enum class DefinitionScope { Unit, Program };
std::unordered_set<string> select_definitions(Module &module, DefinitionScope scope,
                                               const vector<string> &roots);
} // namespace cf::ir
