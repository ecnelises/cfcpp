/* cf-test
purpose = "Combining a tuple with an equally sized pair yields a tuple"
clauses = ["tuple.common.ref","tuple.like"]
mode = "constexpr"
years = [23,26]
*/
#include <tuple>
using T = std::tuple<int, float>;
using U = std::pair<int, double>;
static_assert(
    std::is_same_v<std::common_type_t<T, U>, std::tuple<int, double>>);
