/* cf-test
purpose = "Check every SI typedef whose numerator and denominator fit in intmax_t."
clauses = ["ratio.si"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::is_same_v<std::atto, ratio<1, 1000000000000000000>>);
static_assert(std::is_same_v<std::femto, ratio<1, 1000000000000000>>);
static_assert(std::is_same_v<std::pico, ratio<1, 1000000000000>>);
static_assert(std::is_same_v<std::nano, ratio<1, 1000000000>>);
static_assert(std::is_same_v<std::micro, ratio<1, 1000000>>);
static_assert(std::is_same_v<std::milli, ratio<1, 1000>>);
static_assert(std::is_same_v<std::centi, ratio<1, 100>>);
static_assert(std::is_same_v<std::deci, ratio<1, 10>>);
static_assert(std::is_same_v<std::deca, ratio<10>>);
static_assert(std::is_same_v<std::hecto, ratio<100>>);
static_assert(std::is_same_v<std::kilo, ratio<1000>>);
static_assert(std::is_same_v<std::mega, ratio<1000000>>);
static_assert(std::is_same_v<std::giga, ratio<1000000000>>);
static_assert(std::is_same_v<std::tera, ratio<1000000000000>>);
static_assert(std::is_same_v<std::peta, ratio<1000000000000000>>);
static_assert(std::is_same_v<std::exa, ratio<1000000000000000000>>);
