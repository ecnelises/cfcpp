/* cf-test
purpose = "Default construction value-initializes scalar elements."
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
  std::tuple<int, int> t;
  return std::get<0>(t) + 42;
}
