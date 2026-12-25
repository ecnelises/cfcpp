module;
#include "front/ast.hpp"
#include "front/lower.hpp"
#include "front/modules.hpp"

export module cfcpp.front;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf::front {
using ::cf::front::Context;
using ::cf::front::Function;
using ::cf::front::K;
using ::cf::front::lower;
using ::cf::front::ModuleDeclarations;
using ::cf::front::ModuleGraph;
using ::cf::front::ModuleUnit;
using ::cf::front::Record;
using ::cf::front::Template;
using ::cf::front::Type;
using ::cf::front::Variable;
} // namespace cf::front
