/* cf-test
purpose = "Construct a pair with different element types"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, long> p{2, 40};
  return p.first + p.second;
}
