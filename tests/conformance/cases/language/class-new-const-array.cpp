/* cf-test
purpose = "Recover the complete type of a cv-qualified array."
clauses = ["expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = new const int[2][3]{};
  delete[] p;
  return 42;
}
