/* cf-test
purpose = "Base lower and upper bounds on the supplied ordering."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
int main() {
  std::set<int, std::greater<int>> s{1, 20, 22, 40};
  return *s.lower_bound(23) + *s.upper_bound(22);
}
