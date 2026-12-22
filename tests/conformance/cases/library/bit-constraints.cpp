/* cf-test
purpose = "Bit counting and power-of-two functions participate only for unsigned integer types."
clauses = ["bit.count","bit.pow.two"]
mode = "constexpr"
*/
#include <bit>
template <class T> concept BitInput = requires(T x) { std::popcount(x); std::bit_width(x); };
static_assert(BitInput<unsigned> && BitInput<unsigned char>);
static_assert(!BitInput<int> && !BitInput<bool> && !BitInput<char> && !BitInput<char16_t>);
