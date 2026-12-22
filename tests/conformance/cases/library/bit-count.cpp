/* cf-test
purpose = "Bit operations preserve the promoted narrow width and define the all-zero case."
clauses = ["bit.count","bit.pow.two"]
mode = "constexpr"
*/
#include <bit>
static_assert(std::countl_zero(static_cast<unsigned char>(1)) == 7);
static_assert(std::countl_one(0xf8000000u) == 5);
static_assert(std::countr_one(7ull) == 3);
static_assert(std::countr_zero(0ull) == 64);
static_assert(std::popcount(0x0123456789abcdefull) == 32);
static_assert(std::bit_width(0u) == 0);
static_assert(std::bit_ceil(0u) == 1u);
static_assert(std::bit_floor(0u) == 0u);
static_assert(std::has_single_bit(std::bit_ceil(23u)));
static_assert(std::bit_floor(0xffffffffffffffffull) == (1ull << 63));
