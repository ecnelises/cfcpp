/* cf-test
purpose = "A new complete object spanning two previous ones does not displace its neighbors."
clauses = ["basic.life", "intro.object", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Pair { int a, b; };
int main() {
  alignas(Pair) unsigned char pool[4*sizeof(X)];
  auto left = new (pool) X{10};
  new (pool + sizeof(X)) X{0};
  new (pool + 2*sizeof(X)) X{0};
  auto right = new (pool + 3*sizeof(X)) X{20};
  auto both = new (pool + sizeof(X)) Pair{5, 7};
  return left->n + both->a + both->b + right->n;
}
