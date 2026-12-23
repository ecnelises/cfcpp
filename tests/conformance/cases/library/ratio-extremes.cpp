/* cf-test
purpose = "Multiply reciprocal SI prefixes at the widest supported decimal factor."
clauses = ["ratio.si"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(
    std::ratio_equal_v<std::ratio_multiply<std::exa, std::atto>, ratio<1>>);
