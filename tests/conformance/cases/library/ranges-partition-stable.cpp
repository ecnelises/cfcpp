/* cf-test
purpose = "Preserve within-group order and examine each projected record once."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int key;
  int n;
};
int main() {
  S a[] = {{0, 1}, {1, 40}, {0, 3}, {1, 2}, {0, 5}};
  int n = 0;
  auto r = std::ranges::stable_partition(
      a,
      [&](int x) {
        ++n;
        return x != 0;
      },
      &S::key);
  return n == 5 && r.begin() == a + 2 && a[0].n == 40 && a[2].n == 1 &&
                 a[3].n == 3
             ? a[0].n + a[1].n
             : 1;
}
