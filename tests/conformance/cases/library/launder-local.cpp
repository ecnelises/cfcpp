/* cf-test
purpose = "Preserve cv qualifications and the identity of an uninitialized object."
clauses = ["ptr.launder", "basic.life"]
mode = "run"
result = 42
*/
#include <new>
int main() {
  int n;
  *std::launder(&n) = 42;
  const volatile int* p = &n;
  return *std::launder(p);
}
