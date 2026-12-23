/* cf-test
purpose = "An implicitly convertible pair can be copy initialized"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<short, int> p(40, 2);
  std::pair<int, long> q = p;
  return q.first + q.second;
}
