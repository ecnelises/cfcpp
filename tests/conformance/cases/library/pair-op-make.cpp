/* cf-test
purpose = "A factory result supports indexed access"
clauses = ["pairs.spec","pair.astuple"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  auto p = std::make_pair(40, 2);
  return std::get<0>(p) + p.second;
}
