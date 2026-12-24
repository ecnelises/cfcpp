/* cf-test
purpose = "Initialize a byte enum from an uninitialized unsigned char."
clauses = ["basic.indet", "cstddef.syn", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <cstddef>
int main() {
  unsigned char x;
  std::byte y{x};
  y = std::byte{42};
  return std::to_integer<int>(y);
}
