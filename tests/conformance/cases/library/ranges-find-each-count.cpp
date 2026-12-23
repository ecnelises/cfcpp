/* cf-test
purpose = "Recover the advanced iterator and updated function object."
clauses = ["alg.foreach"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct F {
  int total = 0;
  void operator()(int x) { total += x; }
};
int main() {
  int a[] = {40, 2, 7};
  auto p = std::ranges::for_each_n(a, 2, F{});
  auto q = std::ranges::for_each(a, p.in, F{});
  return p.in == a + 2 && p.fun.total == q.fun.total ? q.fun.total : 1;
}
