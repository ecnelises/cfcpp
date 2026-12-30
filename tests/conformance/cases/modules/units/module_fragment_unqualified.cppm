module;
#include "module_fragment_unqualified.hpp"
export module module_fragment_unqualified;
export namespace ns {
constexpr int invoke() { return foo(40); }
} // namespace ns
