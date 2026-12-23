/* cf-test
purpose = "Copy construction preserves both elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  const std::pair<int, int> p(40, 2);
  auto q = p;
  return q.first + q.second;
}
