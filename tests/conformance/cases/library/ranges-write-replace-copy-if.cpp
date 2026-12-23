/* cf-test
purpose = "Select replacement values by predicate during a copy."
clauses = ["alg.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2}, b[2];
  auto r = std::ranges::replace_copy_if(a, b, [](int i) { return i % 2; }, 40);
  return a[0] == 1 && r.out == b + 2 ? b[0] + b[1] : 1;
}
