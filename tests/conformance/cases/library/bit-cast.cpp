/* cf-test
purpose = "bit_cast preserves IEEE binary32 and binary64 object representations on cfcpp targets."
clauses = ["bit.cast","bit.endian"]
mode = "constexpr"
*/
#include <bit>
static_assert(std::endian::native == std::endian::little);
static_assert(std::bit_cast<float>(0x3f800000u) == 1.0f);
static_assert(std::bit_cast<unsigned long long>(-0.0) == (1ull << 63));
