module;
#include "module_fragment_inline.hpp"
export module module_fragment_inline;
export namespace api {
constexpr int now() { return a + two<int>(); }
} // namespace api
