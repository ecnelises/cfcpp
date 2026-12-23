/* cf-test
purpose = "Lexicographic comparisons defer to the second value when the first values tie"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  auto p = std::make_pair(1, 2);
  auto q = std::make_pair(1, 3);
  return p < q && q > p && p != q && (p <=> q) < 0 ? 42 : 0;
}
