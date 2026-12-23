/* cf-test
purpose = "Reject back on an empty list."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l;
  return l.back(); // cf-fail
}
