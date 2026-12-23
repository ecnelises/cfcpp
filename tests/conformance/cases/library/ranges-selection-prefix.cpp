/* cf-test
purpose = "Retain only the smallest elements fitting the output."
clauses = ["partial.sort.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {75, 40, 41, 2, 80};
  int b[2];
  auto r = std::ranges::partial_sort_copy(a, b);
  return r.in == a + 5 && r.out == b + 2 && b[0] == 2 ? b[0] + b[1] : 1;
}
