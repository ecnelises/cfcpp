/* cf-test
purpose = "Reject front on an empty chain."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l;
  return l.front(); // cf-fail
}
