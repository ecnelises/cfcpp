/* cf-test
purpose = "Trap dereference of an iterator to an extracted node."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s{1};
  auto it = s.begin();
  auto h = s.extract(it);
  return *it; // cf-fail
}
