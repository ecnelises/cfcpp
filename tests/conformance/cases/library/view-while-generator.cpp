/* cf-test
purpose = "Traverse move-only input iterators without caching or restarting the source."
clauses = ["range.take.while.overview", "range.drop.while.overview", "coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
*/
#include <ranges>
#include <generator>
std::generator<int> input() {
  co_yield 1;
  co_yield 20;
  co_yield 22;
  co_yield 99;
}
int main() {
  auto v = input() | std::views::drop_while([](int n) { return n < 20; })
                   | std::views::take_while([](int n) { return n < 30; });
  int sum = 0;
  for (int x : v) sum += x;
  return sum;
}
