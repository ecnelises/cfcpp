#pragma once
#include "front/ast.hpp"

namespace cf::front {
bool empty_class(Ty type);
bool standard_layout(Ty type);
bool layout_compatible(Ty a, Ty b);
int common_bytes(Ty a, Ty b);
void place_empty_bases(Record &record);
} // namespace cf::front
