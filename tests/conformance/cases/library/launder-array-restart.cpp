/* cf-test
purpose = "C++26 admits the address of a destroyed element of a live array."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
[cxx20]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx23]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx26]
result = 42
*/
#include <new>
struct X { int n; };
int main() {
  X a[2]{{1}, {0}};
  a[1].~X();
  auto slot = std::launder(a + 1); // cf-fail
  new (slot) X{42};
  return a[1].n;
}
