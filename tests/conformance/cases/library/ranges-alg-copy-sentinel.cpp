/* cf-test
purpose = "Copy up to a sentinel distinct from its iterator."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int *p;
  friend bool operator==(int *i, S s) { return i == s.p; }
};
int main() {
  int a[] = {40, 2}, b[2]{};
  auto r = std::ranges::copy(a, S{a + 2}, b);
  return r.in == a + 2 && r.out == b + 2 ? b[0] + b[1] : 1;
}
