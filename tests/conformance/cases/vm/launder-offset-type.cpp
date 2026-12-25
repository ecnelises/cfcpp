/* cf-test
purpose = "Laundering at a nonzero offset requires an object of similar type."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  auto first = new (pool + sizeof(X)) X{0};
  new (pool + sizeof(X)) Y{42};
  return std::launder(first)->n; // cf-fail
}
