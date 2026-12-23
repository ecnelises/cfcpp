/* cf-test
purpose = "Search for a successor as well as an exact key."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{6, 20, 22, 40};
  auto a = s.lower_bound(19);
  auto b = s.upper_bound(20);
  return s.upper_bound(40) == s.end() ? *a + *b : 0;
}
