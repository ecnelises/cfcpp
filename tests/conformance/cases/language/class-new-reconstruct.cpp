/* cf-test
purpose = "Replace an object transparently before deleting the new instance."
clauses = ["expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
struct X {
  int n;
};
int main() {
  auto p = new X{1};
  p->~X();
  auto q = ::new (p) X{42};
  auto n = q->n;
  delete q;
  return n;
}
