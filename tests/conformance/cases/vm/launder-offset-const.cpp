/* cf-test
purpose = "Reusing an interior slot for another const object invalidates its old pointer."
clauses = ["basic.life", "ptr.launder", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  auto first = new (pool + sizeof(X)) const X{0};
  new (pool + sizeof(X)) const X{42};
  return first->n; // cf-fail
}
