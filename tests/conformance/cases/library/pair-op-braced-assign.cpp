/* cf-test
purpose = "A braced pair is accepted by move assignment"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, int> p(0, 1);
  p = {40, 2};
  return p.first + p.second;
}
