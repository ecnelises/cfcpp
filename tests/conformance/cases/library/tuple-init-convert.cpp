/* cf-test
purpose = "An lvalue tuple converts implicitly when every source element converts."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::tuple<short, int> s(20, 22);
  std::tuple<int, long> a = s;
  return std::get<0>(a) + std::get<1>(a);
}
