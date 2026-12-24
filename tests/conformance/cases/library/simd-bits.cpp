/* cf-test
purpose = "Count, round and rotate unsigned lanes while preserving signed result widths."
clauses = ["simd.bit"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<unsigned short, 4>;
using I = s::vec<short, 4>;
constexpr V x([](int i) { return static_cast<unsigned short>((1 << i) + 1); });
static_assert(std::same_as<decltype(std::popcount(x)), I>);
static_assert(std::popcount(x)[1] == 2);
static_assert(std::countl_zero(x)[0] == 14 && std::countr_zero(x)[0] == 1);
static_assert(std::byteswap(x)[2] == 1280);
static_assert(std::bit_ceil(x)[3] == 16);
static_assert(std::bit_floor(x)[3] == 8);
static_assert(std::has_single_bit(x).to_ullong() == 1);
constexpr I r([](int i) { return static_cast<short>(i - 5); });
static_assert(std::rotl(x, 1)[0] == 4);
static_assert(s::all_of(std::rotr(std::rotl(x, r), r) == x));
static_assert(std::popcount(3u) == 2);
int main() { return 42; }
