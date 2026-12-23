/* cf-test
purpose = "Remember a value for single-pass input and an output-only inserter."
clauses = ["alg.unique"]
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
#include <vector>
std::generator<int> f() {
  co_yield 40;
  co_yield 40;
  co_yield 2;
}
int main() {
  std::vector<int> b;
  std::ranges::unique_copy(f(), std::back_inserter(b));
  return b.size() == 2 ? b[0] + b[1] : 1;
}
