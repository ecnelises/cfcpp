/* cf-test
purpose = "Consume a generator filter exactly once without copying its iterator."
clauses = ["range.filter.iterator","coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
*/
#include <ranges>
#include <type_traits>
#include <generator>
std::generator<int> items() {
  co_yield 1;
  co_yield 20;
  co_yield 3;
  co_yield 22;
}
int main() {
  auto v = items() | std::views::filter([](int x) { return x % 2 == 0; });
  int sum = 0;
  for (int x : v)
    sum += x;
  return sum;
}
