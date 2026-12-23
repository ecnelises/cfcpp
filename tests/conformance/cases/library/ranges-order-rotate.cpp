/* cf-test
purpose = "Rotate in constant evaluation and locate the original first element."
clauses = ["alg.rotate"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {40, 2, 0, 1, 3};
  auto t = std::ranges::rotate(a, a + 2);
  return t.begin() == a + 3 && t.end() == a + 5 && a[0] == 0 ? t[0] + t[1] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
