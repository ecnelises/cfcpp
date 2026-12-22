/* cf-test
purpose = "Boolean-convertible operands retain built-in short-circuit semantics"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
static_assert(std::is_same_v<decltype(std::cw<1> && std::cw<42>), bool>);
int main() { return 42; }
