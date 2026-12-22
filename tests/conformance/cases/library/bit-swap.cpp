/* cf-test
purpose = "Reversing bytes twice preserves a signed value and one-byte inputs are unchanged."
clauses = ["bit.byteswap"]
mode = "constexpr"
years = [23,26]
*/
#include <bit>
static_assert(std::byteswap(0x12345678u) == 0x78563412u);
static_assert(std::byteswap(std::byteswap(-1234567)) == -1234567);
static_assert(std::byteswap(static_cast<unsigned char>(0xab)) == 0xab);
