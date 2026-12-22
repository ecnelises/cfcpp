/* cf-test
purpose = "An array argument retains the const element type and bound"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
using C = decltype(std::cw<"ok">);
static_assert(std::is_same_v<typename C::value_type, const char[3]>);
int main() { return 42; }
