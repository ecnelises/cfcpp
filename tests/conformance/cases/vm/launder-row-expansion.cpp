/* cf-test
purpose = "Rebinding an element pointer to a row must not make another row reachable."
clauses = ["ptr.launder", "basic.compound", "conv.array"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <new>
int main() {
  int a[2][2]{{1,40},{2,42}};
  auto p = reinterpret_cast<int (*)[2]>(a[0]);
  (void)std::launder(p); // cf-fail
}
