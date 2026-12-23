/* cf-test
purpose = "Traverse a transferred element through an existing iterator after merge."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{20, 22}, t{1};
  auto p = s.begin();
  t.merge(s);
  auto q = p;
  ++q;
  return p == t.find(20) ? *p + *q : 1;
}
