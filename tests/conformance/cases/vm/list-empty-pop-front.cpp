/* cf-test
purpose = "Reject pop_front on an empty list."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l;
  l.pop_front(); // cf-fail
}
