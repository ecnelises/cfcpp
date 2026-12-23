/* cf-test
purpose = "Compare two different specializations of pair"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<short, short> a(1, 2);
  std::pair<int, long> b(1, 3L);
  return a < b && a != b ? 42 : 0;
}
