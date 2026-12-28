#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct Lower;

// [except.handle] Conversion matches are available for a value or const
// reference handler. Exact matches continue to alias the exception object.
bool pointer_handler(Ty type);
void describe_pointer_exception(Context &ctx, ir::Module &module, Ty type,
                                ir::Data &descriptor, bool eval);
void emit_pointer_match(Context &ctx, ir::Module &module, bool eval);
void compare_type_keys(Lower &code, int left, int right, int found, int miss);
int convert_pointer_exception(Lower &code, Ty handler, int exact,
                              int descriptor, int payload, int hit, int next);
} // namespace cf::front
