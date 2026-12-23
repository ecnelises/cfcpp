/* cf-test
purpose = "Derive comparison predicates from the matching bool_constant."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::is_base_of_v<std::true_type,
                                std::ratio_equal<ratio<6, 27>, ratio<2, 9>>>);
