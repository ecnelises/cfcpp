/* cf-test
purpose = "Respect the original order of each equal projected group."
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
  auto end = std::ranges::stable_sort(a, {}, &X::k);
  return end == a + 5 && a[0].id == 1 && a[1].id == 4 && a[4].id == 7
             ? a[2].id + a[3].id
             : 1;
}
