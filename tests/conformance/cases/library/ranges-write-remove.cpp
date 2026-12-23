/* cf-test
purpose = "Return a discarded tail after compacting projected records."
clauses = ["alg.remove"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int n;
};
int main() {
  S a[] = {{0}, {40}, {0}, {2}};
  auto tail = std::ranges::remove(a, 0, &S::n);
  return tail.begin() == a + 2 && tail.end() == a + 4 ? a[0].n + a[1].n : 1;
}
