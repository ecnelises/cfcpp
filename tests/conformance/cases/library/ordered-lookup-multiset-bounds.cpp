/* cf-test
purpose = "Span the entire group of equivalent keys on const lookup."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <iterator>
int main() {
  const std::multiset<int> s{1, 20, 20, 20, 22};
  auto [a, b] = s.equal_range(20);
  return std::distance(a, b) == 3 ? *a + *b : 1;
}
