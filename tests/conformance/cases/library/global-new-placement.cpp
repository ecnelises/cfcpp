/* cf-test
purpose = "Return the supplied pointer from the nonallocating overload."
clauses = ["new.delete.placement"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  int n = 42;
  return ::operator new(4, &n) == &n ? n : 1;
}
