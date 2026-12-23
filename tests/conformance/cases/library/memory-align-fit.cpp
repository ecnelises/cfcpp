/* cf-test
purpose = "Use only the padding bytes in the reported remaining capacity."
clauses = ["ptr.align"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  alignas(16) unsigned char x[64];
  void *p = x + 3;
  std::size_t n = 61;
  auto q = std::align(16, 48, p, n);
  return p == q && q == x + 16 && n == 48 ? 42 : 0;
}
