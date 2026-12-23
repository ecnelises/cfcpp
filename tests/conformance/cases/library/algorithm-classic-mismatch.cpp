/* cf-test
purpose = "Check both bounded and single-ended mismatch overloads."
clauses = ["mismatch"]
mode = "run"
result = 42
hosted = true
[cxx26]
clauses = ["alg.mismatch"]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40, 0}, b[] = {2, 41};
  auto p = std::mismatch(a, a + 2, b);
  auto r = std::mismatch(a, a + 3, b, b + 2);
  return p.first == a + 1 && p.second == b + 1 && r == p ? 42 : 1;
}
