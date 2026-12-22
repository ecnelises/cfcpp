/* cf-test
purpose = "Array and tuple have a reference result when corresponding elements permit one"
clauses = ["tuple.common.ref","tuple.like"]
mode = "constexpr"
years = [23,26]
*/
#include <tuple>
#include <array>
using T = std::tuple<int, short>;
using U = std::array<int, 2>;
static_assert(std::is_same_v<std::common_reference_t<U &, const T &>,
                             std::tuple<const int &, int>>);
