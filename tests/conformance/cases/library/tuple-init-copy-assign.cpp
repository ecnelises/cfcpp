/* cf-test
purpose = "Copy assignment replaces both values."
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
  std::tuple<int, int> u(40, 2), t;
  t = u;
  return std::get<0>(t) + std::get<1>(t);
}
