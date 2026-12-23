/* cf-test
purpose = "Copy assignment accepts a pair with different element types"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<short, short> p(40, 2);
  std::pair<int, long> q;
  q = p;
  return q.first + q.second;
}
