module;
#include "front/ast.hpp"

export module cfcpp.front:ast;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf::front {
using ::cf::front::Context;
using ::cf::front::Function;
using ::cf::front::K;
using ::cf::front::Record;
using ::cf::front::Template;
using ::cf::front::Type;
using ::cf::front::Variable;
} // namespace cf::front
