/* cf-test
purpose = "Select the value completion domain by default"
clauses = ["exec.get.compl.domain"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Dom {};
constexpr auto e = prop{get_completion_domain<set_value_t>, Dom{}};
static_assert(std::same_as<decltype(get_completion_domain<>(e)), Dom>);
int main() { return 42; }
