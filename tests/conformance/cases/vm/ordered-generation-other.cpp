/* cf-test
purpose = "Trap reuse of an old iterator after a handle transfers a key."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{1}, t;
  auto p = s.begin();
  auto h = s.extract(p);
  t.insert(std::move(h));
  return *p; // cf-fail
}
