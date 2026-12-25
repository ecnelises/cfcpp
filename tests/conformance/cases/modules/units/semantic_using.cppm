export module semantic_using;

namespace detail {
export struct Vec2 {
  int x;
  int y;
};
export using IntAlias = int;
export enum class Color { Red = 10, Blue = 20 };
export int base_val = 2;
export int combine(int a) { return a + base_val; }
export int combine(int a, int b) { return a + b; }
export template <class T, int N = 2> struct Box {
  T data[N];
};
} // namespace detail

namespace api {
export using detail::Vec2;
export using detail::IntAlias;
export using detail::base_val;
export using detail::combine;
export using detail::Box;
export using enum detail::Color;
} // namespace api

namespace hidden {
int local_step(int x) { return x; }
} // namespace hidden
using namespace hidden;
export int via_directive(int x) { return local_step(x); }
