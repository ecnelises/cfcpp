/* cf-test
purpose = "Decompose a const equal_range into two iterators."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  const std::set<int> s{20, 22};
  auto [a, b] = s.equal_range(20);
  return s.contains(20) && s.count(79) == 0 ? *a + *b : 1;
}
