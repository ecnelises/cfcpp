/* cf-test
purpose = "Assign converted elements to two references."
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
  int a = 0, b = 0;
  std::tuple<short, long> v(40, 2);
  std::tie(a, b) = v;
  return a + b;
}
