/* cf-test
purpose = "Compute a symmetric difference with a move-only generator iterator."
clauses = ["set.symmetric.difference"]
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
std::generator<int> g() {
  co_yield 2;
  co_yield 7;
}
int main() {
  int a[] = {7, 40}, b[4];
  auto input = g();
  auto r = std::ranges::set_symmetric_difference(input, a, b);
  return r.in1 == input.end() && r.out == b + 2 ? b[0] + b[1] : 1;
}
