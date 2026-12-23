/* cf-test
purpose = "Invoke a pointer-to-member function as a projection."
clauses = ["sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int n;
  constexpr int value() const { return n; }
};
int main() {
  S a[] = {{2}, {40}, {9}};
  std::ranges::sort(a, std::ranges::greater{}, &S::value);
  return a[0].n == 40 ? a[0].n + a[2].n : 1;
}
