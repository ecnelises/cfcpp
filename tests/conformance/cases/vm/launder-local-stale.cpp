/* cf-test
purpose = "A pointer kept across reuse of an automatic object's storage can become stale."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  X first{1};
  X* old = &first;
  new (old) Y{42};
  return old->n; // cf-fail
}
