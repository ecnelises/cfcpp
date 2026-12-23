/* cf-test
purpose = "Find a scalar value during constant evaluation."
clauses = ["alg.find"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
constexpr int f() {
  int a[] = {40, 2, 9};
  auto i = std::ranges::find(a, 2);
  return i == a + 1 ? *a + *i : 1;
}
static_assert(f() == 42);
int main() { return f(); }
