/* cf-test
purpose = "Tuple common types are formed elementwise and handle zero arity"
clauses = ["tuple.common.ref"]
mode = "constexpr"
years = [23,26]
*/
#include <tuple>
using T = std::tuple<int, float>;
using U = std::tuple<short, double>;
static_assert(
    std::is_same_v<std::common_type_t<T, U>, std::tuple<int, double>>);
static_assert(std::is_same_v<std::common_type_t<std::tuple<>, std::tuple<>>,
                             std::tuple<>>);
