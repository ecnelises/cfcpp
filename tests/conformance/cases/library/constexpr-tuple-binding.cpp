/* cf-test
purpose = "A constexpr tuple decomposition preserves the values available through const rvalue accessors."
clauses = ["dcl.struct.bind","tuple.elem"]
mode = "constexpr"
years = [26]
*/
#include <tuple>
constexpr auto [a,b]=std::tuple{2,40};
static_assert(a+b==42);
