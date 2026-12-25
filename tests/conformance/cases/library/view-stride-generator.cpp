/* cf-test
purpose = "A move-only input iterator supports void postfix increment without producing a copy."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator", "coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207, __cpp_lib_generator = 202207 }
*/
#include <ranges>
#include <generator>
std::generator<int> items() {
  co_yield 1;
  co_yield 9;
  co_yield 42;
  co_yield 9;
}
int main() {
  auto v = items() | std::views::stride(2);
  auto i = v.begin();
  static_assert(std::same_as<decltype(i++), void>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  i++;
  int n = *i;
  ++i;
  return i == v.end() ? n : 0;
}
