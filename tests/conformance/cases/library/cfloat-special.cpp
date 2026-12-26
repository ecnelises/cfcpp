/* cf-test
purpose = "Provide infinity and quiet and signaling NaNs of the specified types directly from cfloat."
clauses = ["cfloat.syn", "numeric.limits.members"]
mode = "constexpr"
years = [26]
*/
#include <cfloat>
#if __STDC_VERSION_FLOAT_H__ != 202311L
#error wrong header version
#endif
constexpr auto infinity = INFINITY;
constexpr auto quiet = NAN;
constexpr auto fs = FLT_SNAN;
constexpr auto ds = DBL_SNAN;
constexpr auto ls = LDBL_SNAN;
#include <type_traits>
#include <limits>
#include <bit>
static_assert(std::is_same_v<decltype(INFINITY), float>);
static_assert(std::is_same_v<decltype(NAN), float>);
static_assert(std::is_same_v<decltype(FLT_SNAN), float>);
static_assert(std::is_same_v<decltype(DBL_SNAN), double>);
static_assert(std::is_same_v<decltype(LDBL_SNAN), long double>);
static_assert(infinity == std::numeric_limits<float>::infinity());
static_assert((std::bit_cast<unsigned>(quiet) & 0x7fc00000u) == 0x7fc00000u);
constexpr auto signal = std::bit_cast<unsigned>(fs);
static_assert((signal & 0x7fc00000u) == 0x7f800000u && (signal & 0x003fffffu));
static_assert(signal == std::bit_cast<unsigned>(
                            std::numeric_limits<float>::signaling_NaN()));
static_assert(std::bit_cast<unsigned long long>(ds) ==
              std::bit_cast<unsigned long long>(
                  std::numeric_limits<double>::signaling_NaN()));
static_assert(sizeof(ls) == sizeof(long double));
