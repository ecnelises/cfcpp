/* cf-test
purpose = "Pair reference qualifiers are copied onto their respective elements"
clauses = ["utility.syn"]
mode = "constexpr"
years = [23,26]
*/
#include <utility>
using T = std::pair<int, short>;
using U = std::pair<const int, short &>;
static_assert(std::is_same_v<std::common_reference_t<T &, const U &>,
                             std::pair<const int &, short &>>);
