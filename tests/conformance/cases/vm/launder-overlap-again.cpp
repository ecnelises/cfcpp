/* cf-test
purpose = "Restoring a record after an intervening partial replacement does not restore its old identity."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Pair { int a, b; };
struct Y { int m; };
int main() {
  alignas(Pair) unsigned char pool[sizeof(Pair)];
  auto first = new (pool) Pair{1, 2};
  new (pool + sizeof(int)) Y{1};
  new (pool) Pair{42, 3};
  return first->a; // cf-fail
}
