/* cf-test
purpose = "Check both constexpr adaptor feature macros."
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
#include <version>
static_assert(__cpp_lib_constexpr_queue >= 202502L &&
              __cpp_lib_constexpr_stack >= 202502L);
int main() { return 42; }
