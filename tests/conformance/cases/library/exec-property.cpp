/* cf-test
purpose = "Preserve the stored value type and disable property assignment"
clauses = ["exec.prop"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

namespace ex = std::execution;
struct Q {};
constexpr auto p = ex::prop{Q{}, 42};
static_assert(p.query(Q{}) == 42);
static_assert(std::is_same_v<decltype(p.query(Q{})), const int &>);
static_assert(!std::is_copy_assignable_v<decltype(p)>);
int main() { return 42; }
