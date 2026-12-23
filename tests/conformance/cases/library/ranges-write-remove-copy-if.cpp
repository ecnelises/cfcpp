/* cf-test
purpose = "Skip predicate matches in the destination and retain input order."
clauses = ["alg.remove"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 40, 3, 2};
  int b[2];
  auto r = std::ranges::remove_copy_if(a, b, [](int n) { return n % 2; });
  return r.in == a + 4 && r.out == b + 2 ? b[0] + b[1] : 1;
}
