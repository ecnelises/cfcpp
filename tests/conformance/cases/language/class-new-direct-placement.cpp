/* cf-test
purpose = "Destroy an object placed over scalar storage obtained from operator new."
clauses = ["expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = ::operator new(sizeof(int));
  auto q = ::new (p) int(42);
  auto v = *q;
  delete q;
  return v;
}
