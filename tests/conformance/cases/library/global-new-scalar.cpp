/* cf-test
purpose = "Construct a scalar in raw storage acquired from the global function."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto p = ::operator new(sizeof(int));
  int *i = new (p) int(42);
  int x = *i;
  ::operator delete(p);
  return x;
}
