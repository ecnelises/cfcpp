/* cf-test
purpose = "A byte array member provides storage without replacing its enclosing object."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
struct X { int n; };
struct Store { alignas(X) unsigned char bytes[sizeof(X)]; };
int main() {
  Store* s = new Store;
  X* item = new (s->bytes) X{42};
  int n = std::launder(item)->n;
  item->~X();
  delete s;
  return n;
}
