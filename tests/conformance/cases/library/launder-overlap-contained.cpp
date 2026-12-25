/* cf-test
purpose = "Explicit replacement through a member pointer leaves its enclosing object alive."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Pair { X a, b; };
int main() {
  alignas(Pair) unsigned char pool[2*sizeof(Pair)];
  auto record = new (pool + sizeof(Pair)) Pair{{0}, {2}};
  X *old = &record->a;
  new (old) X{40};
  return old->n + record->b.n;
}
