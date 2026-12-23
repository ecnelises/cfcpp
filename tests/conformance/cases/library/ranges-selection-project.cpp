/* cf-test
purpose = "Apply projections while replacing the output heap root."
clauses = ["partial.sort.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct S {
  int i;
};
int main() {
  S a[] = {{7}, {2}, {40}};
  S b[2];
  auto r = std::ranges::partial_sort_copy(a, b, std::greater<>{}, &S::i, &S::i);
  return r.out == b + 2 && b[0].i == 40 && b[1].i == 7 ? 42 : 1;
}
