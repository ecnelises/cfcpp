/* cf-test
purpose = "Order equivalent records from the left input before right input."
clauses = ["alg.merge"]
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
  X a[] = {{1, 4}, {2, 40}, {2, 2}, {1, 3}, {2, 9}};
  auto e = std::ranges::inplace_merge(a, a + 3, {}, &X::k);
  return e == a + 5 && a[0].id == 4 && a[1].id == 3 && a[4].id == 9
             ? a[2].id + a[3].id
             : 1;
}
