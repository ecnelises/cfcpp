/* cf-test
purpose = "Return the excluded endpoint after erasing a prefix."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{3, 4, 20, 22};
  auto p = s.erase(s.begin(), s.find(20));
  return p == s.begin() && s.size() == 2 ? *p + *s.rbegin() : 1;
}
