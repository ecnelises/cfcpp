module;
#include "module_fragment_qualified.hpp"
export module module_fragment_qualified;
export namespace ns {
constexpr int invoke() { return ::ns::foo(40); }
} // namespace ns
