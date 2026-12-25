/* cf-test
purpose = "After destruction, exact same-type reuse of a non-const slot in a buffer is transparent."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; ~X() {} };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  X *first = new (pool + sizeof(X)) X{0};
  first->~X();
  X *again = new (pool + sizeof(X)) X{42};
  int result = first->n;
  again->~X();
  return result;
}
