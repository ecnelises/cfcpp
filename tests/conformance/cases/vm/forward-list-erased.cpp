/* cf-test
purpose = "Detect dereference after node erasure."
clauses = ["forward.list.modifiers","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx20]
clauses = ["forwardlist.modifiers","basic.life"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42};
  auto p = l.begin();
  l.erase_after(l.before_begin());
  return *p; // cf-fail
}
