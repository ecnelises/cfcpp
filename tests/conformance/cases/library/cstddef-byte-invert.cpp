/* cf-test
purpose = "Double complementation preserves the shifted byte value."
clauses = ["support.types.byteops"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
int main() {
  std::byte b{171};
  b >>= 2;
  return std::to_integer<int>(~(~b));
}
