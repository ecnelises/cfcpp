/* cf-test
purpose = "Leave both the pointer and space unmodified on failure."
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
  auto q = std::align(16, 49, p, n);
  return !q && p == x + 3 && n == 61 ? 42 : 0;
}
