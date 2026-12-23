/* cf-test
purpose = "Preserve single-pass traversal and a non-common sentinel while projecting a generator."
clauses = ["range.transform.sentinel","coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
*/
#include <ranges>
#include <type_traits>
#include <generator>
std::generator<int> gen() {
  co_yield 6;
  co_yield 15;
}
int main() {
  auto v = gen() | std::views::transform([](int x) { return 2 * x; });
  int n = 0;
  for (int x : v)
    n += x;
  return n;
}
