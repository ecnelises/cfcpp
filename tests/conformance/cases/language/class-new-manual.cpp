/* cf-test
purpose = "Allow explicit allocation, placement and direct deallocation."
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
  auto p = ::operator new(sizeof(X));
  X *q = static_cast<X *>(p);
  ::new (q) X{42};
  int i = q->n;
  ::operator delete(q);
  return i;
}
