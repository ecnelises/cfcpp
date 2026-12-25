/* cf-test
purpose = "Laundering a pointer cannot recover a record after a shorter lifetime split its storage."
clauses = ["ptr.launder", "basic.life", "intro.object"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Pair { int a, b; };
struct Y { int m; };
int main() {
  alignas(Pair) unsigned char pool[2*sizeof(Pair)];
  auto first = new (pool) Pair{42, 0};
  new (pool + sizeof(int)) Y{1};
  return std::launder(first)->a; // cf-fail
}
