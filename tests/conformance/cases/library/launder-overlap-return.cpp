/* cf-test
purpose = "Launder finds the latest instance after intermediate partial reuse."
clauses = ["ptr.launder", "basic.life", "intro.object", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct Pair { int a, b; };
struct Y { int m; };
int main() {
  alignas(Pair) unsigned char pool[sizeof(Pair)];
  auto first = new (pool) Pair{1, 2};
  new (pool + sizeof(int)) Y{1};
  new (pool) Pair{42, 3};
  return std::launder(first)->a;
}
