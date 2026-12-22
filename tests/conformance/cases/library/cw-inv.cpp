/* cf-test
purpose = "An integer wrapper has no valid call operator"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
static_assert(!std::is_invocable_v<std::constant_wrapper<42>, int>);
int main() { return 42; }
