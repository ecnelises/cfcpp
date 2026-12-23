/* cf-test
purpose = "Stop mismatch when a move-only iterator reaches its sentinel."
clauses = ["mismatch"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207}
[cxx26]
clauses = ["alg.mismatch"]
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
  int a[] = {40, 2, 1};
  auto g = gen();
  auto r = std::ranges::mismatch(g, a);
  return r.in1 == g.end() && r.in2 == a + 2 ? 42 : 1;
}
