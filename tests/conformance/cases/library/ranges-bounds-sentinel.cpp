/* cf-test
purpose = "Find the right boundary at a distinct sentinel."
clauses = ["equal.range","binary.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int *p;
  friend bool operator==(int *p, S s) { return p == s.p; }
};
int main() {
  int a[] = {2, 40, 40};
  auto r = std::ranges::equal_range(a, S{a + 3}, 40);
  return r.size() == 2 && std::ranges::binary_search(a, S{a + 3}, 40) ? 42 : 1;
}
