/* cf-test
purpose = "Recognize an object nested at the address of its enclosing record."
clauses = ["ptr.launder", "basic.life", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Box { X member; };
int main() {
  Box b{{42}};
  return std::launder(reinterpret_cast<X*>(&b))->n;
}
