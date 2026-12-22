/* cf-test
purpose = "An aggregate with no padding round-trips through an equal-width unsigned representation."
clauses = ["bit.cast"]
mode = "constexpr"
*/
#include <bit>
struct Parts { unsigned short lo, hi; };
static_assert(sizeof(Parts) == sizeof(unsigned));
constexpr auto v = std::bit_cast<Parts>(0x12345678u);
static_assert(v.lo == 0x5678u && v.hi == 0x1234u);
static_assert(std::bit_cast<unsigned>(v) == 0x12345678u);
