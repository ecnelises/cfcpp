module;
#include "ir/ir.hpp"

export module cfcpp.ir:model;
export import cfcpp.base;

export namespace cf::ir {
using ::cf::ir::Function;
using ::cf::ir::Inst;
using ::cf::ir::Module;
using ::cf::ir::Op;
using ::cf::ir::optimize;
using ::cf::ir::Type;
} // namespace cf::ir
