/* cf-test
purpose = "Implicit element conversions permit copy-list-initialization"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, int> p = {40, 2};
  return p.first + p.second;
}
