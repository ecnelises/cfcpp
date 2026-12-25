module;
#include "tools/link.hpp"

export module cfcpp.tools:link;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf {
using ::cf::Action;
using ::cf::emit_native;
using ::cf::native_output;
using ::cf::Options;
} // namespace cf
