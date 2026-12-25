/* cf-test
purpose = "A retained member pointer keeps the enclosing const object's identity."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
int main() {
  auto p = new const X{0};
  auto old = &p->n;
  new (const_cast<X*>(p)) const X{42};
  return *old; // cf-fail
}
