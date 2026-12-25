/* cf-test
purpose = "A dynamic array keeps its identity while one element is destroyed."
clauses = ["ptr.launder", "basic.compound", "expr.new"]
mode = "run"
[cxx20]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx23]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
[cxx26]
result = 42
hosted = true
*/
#include <new>
struct X { int n; };
int main() {
  auto a = new X[2]{{1},{0}};
  a[1].~X();
  auto slot = std::launder(a + 1); // cf-fail
  new (slot) X{42};
  int result = a[1].n;
  delete[] a;
  return result;
}
