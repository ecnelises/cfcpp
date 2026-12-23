/* cf-test
purpose = "Copy assignment replaces both elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, long> p(40, 2), q;
  q = p;
  return q.first + q.second;
}
