/* cf-test
purpose = "The common type of two pairs is computed for each element"
clauses = ["utility.syn"]
mode = "constexpr"
years = [23,26]
*/
#include <utility>
using T = std::pair<int, float>;
using U = std::pair<short, double>;
static_assert(std::is_same_v<std::common_type_t<T, U>, std::pair<int, double>>);
