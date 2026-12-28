#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct Lower;

// Public MSVC descriptors have a writable cache and an inline decorated
// name. The exception evaluator still uses cfcpp's private type records.
string microsoft_descriptor(Ty type);
string microsoft_locator(const DispatchTable &table);
int microsoft_cd_offset(const Record &r, const DispatchTable &table);
void emit_microsoft_hierarchy(ir::Module &module, const Record &r);
void emit_microsoft_type(Context &ctx, ir::Module &module, Ty type,
                         ir::Data &info, bool eval);
int microsoft_typeid(Lower &code, int table);
void microsoft_cast(Lower &code, int pointer, int receiver, int table, Ty from,
                    Ty to, int result, int done);
} // namespace cf::front
