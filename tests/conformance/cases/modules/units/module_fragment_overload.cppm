module;
#include "module_fragment_overload.hpp"
export module module_fragment_overload;
export namespace api {
constexpr int choose(long) { return 1; }
constexpr int other(double) { return 2; }
constexpr int sum() { return choose(0) + ::api::other(0); }
} // namespace api
