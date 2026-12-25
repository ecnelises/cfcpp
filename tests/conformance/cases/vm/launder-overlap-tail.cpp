/* cf-test
purpose = "A replacement overlapping only the tail ends the whole old object's lifetime."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Pair { int a, b; };
struct Y { int m; };
int main() {
  alignas(Pair) unsigned char pool[sizeof(Pair)];
  auto first = new (pool) Pair{42, 0};
  new (pool + sizeof(int)) Y{1};
  return first->a; // cf-fail
}
