/* cf-test
purpose = "Subtract occurrences without removing unrelated values."
clauses = ["set.difference"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 2, 7, 40}, b[] = {2, 7, 8};
  int c[4];
  auto r = std::ranges::set_difference(a, b, c);
  return r.in == a + 4 && r.out == c + 2 ? c[0] + c[1] : 1;
}
