/* cf-test
purpose = "Convert a temporary tuple from its forwarded elements."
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
  std::tuple<long, int> t = std::tuple<int, short>(40, 2);
  return std::get<0>(t) + std::get<1>(t);
}
