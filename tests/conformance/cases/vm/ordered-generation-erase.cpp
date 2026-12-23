/* cf-test
purpose = "Reject erasure through an iterator invalidated by extraction."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
#include <utility>
int main() {
  std::map<int, int> m{{1, 2}};
  auto p = m.begin();
  auto h = m.extract(p);
  m.insert(std::move(h));
  m.erase(p); // cf-fail
}
