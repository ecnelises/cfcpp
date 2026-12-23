/* cf-test
purpose = "Trap access to a handle emptied by successful insertion."
clauses = ["container.node.observers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{1};
  auto h = s.extract(1);
  s.insert(std::move(h));
  return h.value(); // cf-fail
}
