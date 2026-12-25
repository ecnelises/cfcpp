/* cf-test
purpose = "An original mutable object can be replaced transparently by a const object."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
int main() {
  alignas(X) unsigned char bytes[sizeof(X)];
  X* first = new (bytes) X{0};
  new (first) const X{42};
  return first->n;
}
