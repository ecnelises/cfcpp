/* cf-test
purpose = "Assign from a pair to a temporary tuple of references."
clauses = ["tuple.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int x = 0, y = 0;
  std::tie(x, y) = std::make_pair(40, 2);
  return x + y;
}
