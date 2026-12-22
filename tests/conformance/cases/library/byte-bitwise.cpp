/* cf-test
purpose = "Bitwise operations on byte preserve the appropriate unsigned char bits."
clauses = ["support.types.byteops"]
mode = "constexpr"
*/
#include <cstddef>
constexpr auto x = static_cast<std::byte>(0x35);
constexpr auto y = static_cast<std::byte>(0x1f);
static_assert(std::to_integer<unsigned>(x & y) == 0x15);
static_assert(std::to_integer<unsigned>(x ^ y) == 0x2a);
