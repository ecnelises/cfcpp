/* cf-test
purpose = "Storage spanning distinct occupants invalidates both of their generations."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
struct Pair { int a, b; };
int main() {
  alignas(Pair) unsigned char pool[3*sizeof(X)];
  new (pool) X{1};
  auto last = new (pool + sizeof(X)) X{2};
  new (pool) Pair{0, 42};
  return last->n; // cf-fail
}
