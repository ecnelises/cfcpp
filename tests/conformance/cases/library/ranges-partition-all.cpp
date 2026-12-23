/* cf-test
purpose = "Keep all elements when the predicate holds for every value."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 40, 2, 3, 5};
  int n = 0;
  auto r = std::ranges::partition(a, [&](int x) {
    ++n;
    return x > 0;
  });
  return r.empty() && n == 5 && r.begin() == a + 5 ? 42 : 1;
}
