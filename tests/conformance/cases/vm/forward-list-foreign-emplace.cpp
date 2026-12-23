/* cf-test
purpose = "Do not insert at a position in a different chain."
clauses = ["forward.list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42}, r{2};
  l.emplace_after(r.begin(), 4); // cf-fail
}
