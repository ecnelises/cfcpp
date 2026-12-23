/* cf-test
purpose = "Default construction value-initializes both scalar elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, int> p;
  return p.first + p.second + 42;
}
