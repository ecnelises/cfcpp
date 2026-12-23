/* cf-test
purpose = "Reject the old owner after transferring a valid iterator."
clauses = ["list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42}, r{2};
  auto p = r.begin();
  l.splice(l.begin(), r, p);
  r.erase(p); // cf-fail
}
