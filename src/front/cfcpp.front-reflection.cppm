module;
#include "front/reflection.hpp"

export module cfcpp.front:reflection;
export import cfcpp.base;
export import :ast;

export namespace cf::front {
using ::cf::front::Entity;
using ::cf::front::EvaluationContext;
using ::cf::front::Reflection;
using ::cf::front::reflections;
using ::cf::front::ReflectionStore;
} // namespace cf::front
