/* cf-test
purpose = "Retain duplicate record order under a custom comparator."
clauses = ["stable.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct X {
  int k;
  int id;
};
int main() {
  X a[] = {{2, 40}, {1, 1}, {2, 2}, {1, 4}, {2, 7}};
  std::stable_sort(a, a + 5, [](const X &l, const X &r) { return l.k < r.k; });
  return a[0].id == 1 && a[1].id == 4 && a[4].id == 7 ? a[2].id + a[3].id : 1;
}
