/* cf-test
purpose = "Detect dereference after node erasure."
clauses = ["list.modifiers","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <list>
int main() {
  std::list<int> l{42};
  auto p = l.begin();
  l.erase(p);
  return *p; // cf-fail
}
