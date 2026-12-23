/* cf-test
purpose = "Compare integer sequences and reverse lexicographic order."
clauses = ["alg.three.way","alg.lex.comparison"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40}, b[] = {2, 41};
  auto c = std::lexicographical_compare_three_way(a, a + 2, b, b + 2);
  return c < 0 && std::lexicographical_compare(b, b + 2, a, a + 2,
                                               std::greater<>())
             ? 42
             : 1;
}
