/* cf-test
purpose = "Follow a same-type replacement after an explicit destructor."
clauses = ["ptr.launder", "basic.life", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
struct X { int n; };
int main() {
  X* first = new X{0};
  first->~X();
  new (first) X{42};
  int n = first->n;
  delete first;
  return n;
}
