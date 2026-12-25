/* cf-test
purpose = "Partial reuse of a record invalidates a retained pointer to its last member."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Pair { int a, b; };
struct Y { int m; };
int main() {
  alignas(Pair) unsigned char pool[sizeof(Pair)];
  auto first = new (pool) Pair{0, 42};
  int *last = &first->b;
  new (pool) Y{1};
  return *last; // cf-fail
}
