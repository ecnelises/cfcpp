/* cf-test
purpose = "Reject a splice position inside the transferred range."
clauses = ["list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42, 3};
  l.splice(l.begin(), l, l.begin(), l.end()); // cf-fail
}
