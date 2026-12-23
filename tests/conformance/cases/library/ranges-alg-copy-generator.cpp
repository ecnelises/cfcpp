/* cf-test
purpose = "Do not copy the move-only iterator of a generator."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <generator>
std::generator<int> gen() {
  co_yield 40;
  co_yield 2;
}
int main() {
  int b[2];
  auto g = gen();
  auto r = std::ranges::copy(g, b);
  return r.in == g.end() ? b[0] + b[1] : 1;
}
