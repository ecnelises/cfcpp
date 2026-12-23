/* cf-test
purpose = "Lexicographic comparison prefers the strict prefix."
clauses = ["alg.lex.comparison"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40};
  int b[] = {2, 40, 9};
  return std::ranges::lexicographical_compare(a, b) &&
                 !std::ranges::lexicographical_compare(b, a)
             ? 42
             : 1;
}
