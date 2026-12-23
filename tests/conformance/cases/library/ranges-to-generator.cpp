/* cf-test
purpose = "Consume a single-pass coroutine range with a move-only iterator."
clauses = ["range.utility.conv.to","coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202,__cpp_lib_generator = 202207}
*/
#include <ranges>
#include <vector>
#include <type_traits>
#include <generator>
std::generator<int> g() {
  co_yield 21;
  co_yield 42;
}
int main() {
  auto v = std::ranges::to<std::vector>(g());
  return v.size() == 2 ? v.back() : 1;
}
