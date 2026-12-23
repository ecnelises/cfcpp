/* cf-test
purpose = "Advertise both C++26 ratio feature macros."
clauses = ["ratio.syn"]
mode = "constexpr"
years = [26]
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(__cpp_lib_ratio == 202306L &&
              __cpp_lib_freestanding_ratio == 202306L);
