/* cf-test
purpose = "Cast a byte with unknown bits between the two permitted types."
clauses = ["basic.indet", "cstddef.syn", "expr.static.cast"]
mode = "run"
result = 42
*/
#include <cstddef>
int main() {
  unsigned char x;
  auto y = static_cast<std::byte>(x);
  auto z = static_cast<unsigned char>(y);
  z = 42;
  return z;
}
