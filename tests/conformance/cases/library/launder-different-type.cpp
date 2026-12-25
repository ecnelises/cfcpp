/* cf-test
purpose = "Rebind an old address to the type now occupying its storage."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  alignas(X) unsigned char bytes[sizeof(X)];
  auto first = new (bytes) X{0};
  new (first) Y{42};
  return std::launder(reinterpret_cast<Y*>(first))->m;
}
