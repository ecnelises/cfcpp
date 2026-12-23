/* cf-test
purpose = "Move construction initializes both elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  auto p = std::make_pair(40, 2);
  auto q = std::move(p);
  return q.first + q.second;
}
