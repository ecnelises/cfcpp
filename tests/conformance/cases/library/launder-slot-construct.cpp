/* cf-test
purpose = "Construction in one slot is transparent to an old pointer after destroy_at."
clauses = ["basic.life", "intro.object", "specialized.construct"]
mode = "run"
result = 42
*/
#include <new>
#include <memory>
struct X { int n; };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  auto first = new (pool + sizeof(X)) X{0};
  std::destroy_at(first);
  std::construct_at(first, X{42});
  return first->n;
}
