/* cf-test
purpose = "Return the live move-only iterator of an input generator."
clauses = ["alg.find"]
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
  co_yield 0;
  co_yield 42;
  co_yield 2;
}
int main() {
  auto g = gen();
  auto i = std::ranges::find_if(g, [](int n) { return n != 0; });
  return *i;
}
