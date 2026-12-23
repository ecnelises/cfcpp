/* cf-test
purpose = "Use ordinary C++20 iterator shifts in sequence."
clauses = ["alg.shift"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2, 40, 0};
  auto x = std::shift_left(a, a + 4, 1);
  auto y = std::shift_right(a, a + 4, 1);
  return x == a + 3 && y == a + 1 ? a[1] + a[2] : 1;
}
