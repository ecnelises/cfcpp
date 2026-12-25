module;
#include "front/modules.hpp"

export module cfcpp.front:modules;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf::front {
using ::cf::front::ModuleDeclarations;
using ::cf::front::ModuleGraph;
using ::cf::front::ModuleUnit;
} // namespace cf::front
