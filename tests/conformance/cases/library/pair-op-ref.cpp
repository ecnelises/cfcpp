/* cf-test
purpose = "Converting assignment writes through reference elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int x = 1, y = 1;
  std::pair<int &, int &> p(x, y);
  p = std::make_pair(40, 2);
  return x + y;
}
