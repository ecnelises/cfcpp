#pragma once
#include "front/ast.hpp"

namespace cf::front {
// Record the layout once for both fixed member accesses and dynamically
// selected data members denoted by a pointer to member.
void describe_union(ir::Module &module, Record &record);
} // namespace cf::front
