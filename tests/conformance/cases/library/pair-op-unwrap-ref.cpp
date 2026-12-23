/* cf-test
purpose = "make_pair unwraps reference_wrapper into a reference element"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
#include <functional>
int main() {
  int n = 20;
  auto p = std::make_pair(std::ref(n), 2);
  p.first = 40;
  return n + p.second;
}
