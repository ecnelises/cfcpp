/* cf-test
purpose = "A negative count leaves both positions unchanged."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2};
  int b[2];
  auto x = std::ranges::copy_n(a, -1, b);
  auto y = std::ranges::copy_n(x.in, 2, x.out);
  return y.in == a + 2 && y.out == b + 2 ? b[0] + b[1] : 1;
}
