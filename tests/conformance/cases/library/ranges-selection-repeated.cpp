/* cf-test
purpose = "Preserve the ordering boundary around a repeated selected value."
clauses = ["alg.nth.element"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[85];
  for (int i = 0; i < 85; ++i)
    a[i] = i % 5;
  std::ranges::nth_element(a, a + 42);
  if (a[42] != 2)
    return 1;
  for (int i = 0; i < 42; ++i)
    if (a[i] > 2)
      return 2;
  for (int i = 42; i < 85; ++i)
    if (a[i] < 2)
      return 3;
  return 42;
}
