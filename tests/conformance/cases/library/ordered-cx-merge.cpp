/* cf-test
purpose = "Transfer only nonconflicting multiset nodes in constant evaluation."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
constexpr int f() {
  std::set<int> s{1, 22};
  std::multiset<int> t{20, 22};
  s.merge(t);
  return t.size() == 1 ? *s.find(20) + *t.begin() : 0;
}
static_assert(f() == 42);
int main() { return f(); }
