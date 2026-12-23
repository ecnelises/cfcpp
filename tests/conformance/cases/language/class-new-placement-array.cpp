/* cf-test
purpose = "Do not add overhead to the nonallocating placement array form."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
alignas(int) unsigned char data[64];
int main() {
  auto p = ::new (data) int[2]{20, 22};
  return p[0] + p[1];
}
