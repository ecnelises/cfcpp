/* cf-test
purpose = "Trap a stale iterator when its original node is reinserted."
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
  return *p; // cf-fail
}
