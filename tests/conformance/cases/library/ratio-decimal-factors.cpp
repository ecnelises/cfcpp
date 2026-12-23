/* cf-test
purpose = "Expose exact milli and kilo SI prefix types."
clauses = ["ratio.si"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::is_same_v<std::kilo, ratio<1000>> &&
              std::is_same_v<std::milli, ratio<1, 1000>>);
