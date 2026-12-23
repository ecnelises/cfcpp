/* cf-test
purpose = "Trap comparison through an iterator invalidated by extraction."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{1};
  auto p = s.begin();
  auto h = s.extract(p);
  s.insert(std::move(h));
  return p == s.begin(); // cf-fail
}
