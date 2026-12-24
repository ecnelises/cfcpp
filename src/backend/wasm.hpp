#pragma once
#include "ir/ir.hpp"

namespace cf::backend {
string wasm(ir::Module module, string entry);
}
