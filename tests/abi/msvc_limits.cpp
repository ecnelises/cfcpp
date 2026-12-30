#include <bit>
#include <limits>
using F = std::numeric_limits<float>;
using D = std::numeric_limits<double>;
using L = std::numeric_limits<long double>;
using U64 = unsigned long long;
static_assert(F::is_iec559 && D::is_iec559 && L::is_iec559);
static_assert(std::numeric_limits<long long>::min() ==
              -9223372036854775807LL - 1);
static_assert(std::numeric_limits<U64>::max() == ~U64(0));
static_assert(std::bit_cast<unsigned>(F::infinity()) == 0x7f800000);
static_assert(std::bit_cast<U64>(D::infinity()) == 0x7ff0000000000000ULL);
static_assert(std::bit_cast<U64>(L::infinity()) == 0x7ff0000000000000ULL);
static_assert(std::bit_cast<unsigned>(F::quiet_NaN()) == 0x7fc00000);
static_assert(std::bit_cast<U64>(L::quiet_NaN()) == 0x7ff8000000000000ULL);
static_assert(std::bit_cast<U64>(D::signaling_NaN()) == 0x7ff0000000000001ULL);
// cl may set the quiet bit when returning a signaling float by value.
static_assert((std::bit_cast<unsigned>(F::signaling_NaN()) & ~0x400000u) ==
              0x7f800001);
static_assert(std::bit_cast<U64>(__builtin_nan("0x2a")) ==
              0x7ff800000000002aULL);
int main() {
  auto inf = L::infinity();
  auto nan = D::quiet_NaN();
  return inf > L::max() && std::bit_cast<U64>(nan) == 0x7ff8000000000000ULL ? 42
                                                                            : 1;
}
