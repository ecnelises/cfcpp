/* cf-test
purpose = "Require a byte at the supplied address."
clauses = ["ptr.launder", "basic.compound"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <new>
int main() {
  int a[2]{};
  (void)std::launder(a + 2); // cf-fail
}
