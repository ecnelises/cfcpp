/* cf-test
purpose = "A new int in the exact storage of an int member preserves the record even through its original buffer."
clauses = ["intro.object", "basic.life", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct Pair { int a, b; };
int main() {
  alignas(Pair) unsigned char pool[sizeof(Pair)];
  auto p = new (pool) Pair{1, 0};
  auto next = new (pool + sizeof(int)) int(41);
  return next == &p->b ? p->a + p->b : 1;
}
