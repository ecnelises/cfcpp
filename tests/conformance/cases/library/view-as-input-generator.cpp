/* cf-test
purpose = "Pass through a move-only generator without adding an iterator wrapper."
clauses = ["range.as.input.overview","coro.generator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <generator>
std::generator<int> g() {
  co_yield 20;
  co_yield 22;
}
int main() {
  auto v = g() | std::views::as_input;
  static_assert(std::is_same_v<decltype(v), std::generator<int>>);
  int n = 0;
  for (int i : v)
    n += i;
  return n;
}
