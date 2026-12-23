/* cf-test
purpose = "Return the end iterator after replacing matches in place."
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
  int a[] = {20, 2};
  auto i = std::ranges::replace_if(a, [](int x) { return x == 20; }, 40);
  return i == a + 2 ? a[0] + a[1] : 1;
}
