/* cf-test
purpose = "Sort in descending order up to a different sentinel type."
clauses = ["sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int *p;
  friend bool operator==(int *p, S s) { return p == s.p; }
};
int main() {
  int a[] = {4, 2, 40};
  auto e = std::ranges::sort(a, S{a + 3}, std::ranges::greater{});
  return e == a + 3 && a[1] == 4 ? a[0] + a[2] : 1;
}
