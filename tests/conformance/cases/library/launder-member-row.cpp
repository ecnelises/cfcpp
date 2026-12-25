/* cf-test
purpose = "A corresponding direct member can lie in the second element of a member array."
clauses = ["intro.object", "basic.life", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct Pair { int a, b; };
struct Record { Pair parts[2]; };
int main() {
  alignas(Record) unsigned char pool[sizeof(Record)];
  auto p = new (pool) Record{{{1, 2}, {3, 4}}};
  new (pool + sizeof(Pair) + sizeof(int)) int(41);
  return p->parts[0].a + p->parts[1].b;
}
