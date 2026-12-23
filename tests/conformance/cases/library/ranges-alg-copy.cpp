/* cf-test
purpose = "Copy an array and check both returned positions in constant evaluation."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
constexpr int f() {
  int a[] = {40, 2};
  int b[2]{};
  auto [i, o] = std::ranges::copy(a, b);
  return i == a + 2 && o == b + 2 ? b[0] + b[1] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
