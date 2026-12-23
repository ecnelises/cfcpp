/* cf-test
purpose = "Reject a splice position inside the transferred range."
clauses = ["forward.list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42, 3};
  l.splice_after(l.begin(), l, l.before_begin(), l.end()); // cf-fail
}
