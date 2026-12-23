/* cf-test
purpose = "Process the requested prefix using ordinary for_each_n."
clauses = ["alg.foreach"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {39, 1, 9};
  auto p = std::for_each_n(a, 2, [](int &x) { ++x; });
  return p == a + 2 ? a[0] + a[1] : 1;
}
