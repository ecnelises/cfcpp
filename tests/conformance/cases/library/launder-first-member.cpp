/* cf-test
purpose = "A replacement may contain an object of the requested type at offset zero."
clauses = ["ptr.launder", "basic.compound", "basic.life"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Box { X value; };
int main() {
  alignas(X) unsigned char bytes[sizeof(X)];
  auto first = new (bytes) X{0};
  new (first) Box{{42}};
  return std::launder(first)->n;
}
