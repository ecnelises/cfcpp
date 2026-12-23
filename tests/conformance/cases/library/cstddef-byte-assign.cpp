/* cf-test
purpose = "Compound byte shifts and bitwise assignment are usable during constant evaluation."
clauses = ["support.types.byteops"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
constexpr int f() {
  std::byte b{5};
  b <<= 3;
  b |= std::byte{7};
  b &= std::byte{43};
  b ^= std::byte{1};
  return std::to_integer<int>(b);
}
static_assert(f() == 42);
int main() { return f(); }
