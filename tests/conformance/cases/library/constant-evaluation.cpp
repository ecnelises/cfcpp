/* cf-test
purpose = "is_constant_evaluated distinguishes a static assertion from an ordinary evaluated call."
clauses = ["meta.const.eval"]
mode = "run"
result = 2
*/
#include <type_traits>
constexpr int mode() { return std::is_constant_evaluated() ? 1 : 2; }
static_assert(mode() == 1);
int main() { return mode(); }
