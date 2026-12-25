/* cf-test
purpose = "An address obtained for an inactive array element does not start its lifetime."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <new>
struct X { int n; };
int main() {
  X a[2]{{1}, {0}};
  a[1].~X();
  auto slot = std::launder(a + 1);
  return slot->n; // cf-fail
}
