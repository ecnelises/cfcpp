/* cf-test
purpose = "Obtain a pointer to a new complete const object in dynamic storage."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
struct X { int n; };
int main() {
  const X* first = new const X{1};
  new (const_cast<X*>(first)) const X{42};
  auto current = std::launder(first);
  int n = current->n;
  delete current;
  return n;
}
