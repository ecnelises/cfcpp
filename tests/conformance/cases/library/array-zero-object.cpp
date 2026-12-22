/* cf-test
purpose = "A zero-sized array can be initialized without constructing any objects of the element type."
clauses = ["array.zero"]
mode = "constexpr"
*/
#include <array>
struct Unavailable { Unavailable() = delete; };
constexpr std::array<Unavailable,0> a{};
static_assert(a.size()==0 && a.begin()==a.end());
