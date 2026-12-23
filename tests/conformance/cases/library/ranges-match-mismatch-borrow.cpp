/* cf-test
purpose = "Borrow only the lvalue iterator of two differently owned inputs."
clauses = ["mismatch"]
mode = "run"
result = 42
hosted = true
[cxx26]
clauses = ["alg.mismatch"]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  int a[] = {40, 2};
  auto r = std::ranges::mismatch(a, std::vector<int>{40, 1});
  static_assert(std::is_same_v<decltype(r.in2), std::ranges::dangling>);
  return r.in1 == a + 1 ? 40 + *r.in1 : 1;
}
