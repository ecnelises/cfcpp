/* cf-test
purpose = "Remember extrema of a single-pass generator independently."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 40;
  co_yield 2;
  co_yield 3;
  co_yield 21;
}
int main() {
  auto r = std::ranges::minmax(f());
  return r.min + r.max;
}
