/* cf-test
purpose = "Check ordinary random-access sorting and prefix detection."
clauses = ["sort","is.sorted"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {3, 42, 1};
  std::sort(a, a + 3);
  return std::is_sorted(a, a + 3) ? a[2] : 1;
}
