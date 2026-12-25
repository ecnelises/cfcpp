/* cf-test
purpose = "Replacing storage by an unrelated type breaks transparent replacement."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  alignas(X) unsigned char bytes[sizeof(X)];
  auto p = new (bytes) X{0};
  new (p) Y{42};
  return p->n; // cf-fail
}
