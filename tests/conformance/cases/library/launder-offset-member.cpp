/* cf-test
purpose = "A replacement at a nonzero offset can supply a similar first member to launder."
clauses = ["ptr.launder", "basic.life", "intro.object", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Box { X value; };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  X* first = new (pool + sizeof(X)) X{1};
  new (pool + sizeof(X)) Box{{42}};
  return std::launder(first)->n;
}
