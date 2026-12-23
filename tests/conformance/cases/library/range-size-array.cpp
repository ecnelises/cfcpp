/* cf-test
purpose = "Query the extent and contiguous storage of a built-in array"
clauses = ["range.prim.size","range.prim.ssize","range.prim.data","range.prim.empty"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
constexpr int f() {
  int x[] = {42, 1};
  static_assert(std::ranges::contiguous_range<decltype(x)>);
  static_assert(std::same_as<decltype(std::ranges::ssize(x)), std::ptrdiff_t>);
  return std::ranges::size(x) == 2 && !std::ranges::empty(x) &&
                 std::ranges::ssize(x) == 2
             ? *std::ranges::data(x)
             : 0;
}
static_assert(f() == 42);
int main() { return f(); }
