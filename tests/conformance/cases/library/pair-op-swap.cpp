/* cf-test
purpose = "Specialized swap exchanges two mutable pairs"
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
  auto q = std::make_pair(40, 2);
  std::swap(p, q);
  return p.first + p.second;
}
