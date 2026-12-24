/* cf-test
purpose = "Copy a volatile std::byte and discard the result."
clauses = ["basic.indet", "cstddef.syn"]
mode = "run"
result = 42
*/
#include <cstddef>
int main() {
  volatile std::byte b;
  std::byte x = b;
  return 42;
}
