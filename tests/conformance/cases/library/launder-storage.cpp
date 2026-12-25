/* cf-test
purpose = "Obtain an object pointer from the bytes providing its storage."
clauses = ["ptr.launder", "basic.compound", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
int main() {
  alignas(X) unsigned char bytes[sizeof(X)];
  new (bytes) X{42};
  return std::launder(reinterpret_cast<X*>(bytes))->n;
}
