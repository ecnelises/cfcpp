/* cf-test
purpose = "Elementwise common references preserve cvref qualifications independently"
clauses = ["tuple.common.ref"]
mode = "constexpr"
years = [23,26]
*/
#include <tuple>
using T = std::tuple<int, float>;
using U = std::tuple<const int, double>;
static_assert(std::is_same_v<std::common_reference_t<const T &, U &>,
                             std::tuple<const int &, double>>);
