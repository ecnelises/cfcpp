/* cf-test
purpose = "Deallocate a const-qualified object."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = new const int(42);
  int n = *p;
  delete p;
  return n;
}
