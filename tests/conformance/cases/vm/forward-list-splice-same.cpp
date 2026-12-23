/* cf-test
purpose = "Reject splicing an entire chain into itself."
clauses = ["forward.list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42};
  l.splice_after(l.before_begin(), l); // cf-fail
}
