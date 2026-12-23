/* cf-test
purpose = "Deduce a pair and decompose its elements"
clauses = ["pairs.pair","dcl.struct.bind"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair p(40, 2);
  auto [x, y] = p;
  return x + y;
}
