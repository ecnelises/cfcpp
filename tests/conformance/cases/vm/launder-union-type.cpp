/* cf-test
purpose = "Reject an inactive member with no similar object at the address."
clauses = ["ptr.launder", "class.union"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
union U { int a; int b; float f; };
int main() {
  U u{42};
  (void)std::launder(&u.f); // cf-fail
}
