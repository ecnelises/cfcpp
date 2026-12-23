/* cf-test
purpose = "Select the output prefix of a move-only input generator."
clauses = ["partial.sort.copy"]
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
  co_yield 40;
  co_yield 50;
  co_yield 2;
}
int main() {
  int b[2];
  auto r = std::ranges::partial_sort_copy(f(), b);
  return r.out == b + 2 ? b[0] + b[1] : 1;
}
