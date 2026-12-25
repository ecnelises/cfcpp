/* cf-test
purpose = "A representation copy of an object must check its incarnation."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
int main() {
  auto p = new const X{0};
  new (const_cast<X*>(p)) const X{42};
  X copy = *p; // cf-fail
  return copy.n;
}
