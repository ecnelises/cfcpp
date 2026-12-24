/* cf-test
purpose = "Select the receiver domain through a property"
clauses = ["exec.get.domain"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Dom {};
constexpr auto e = prop{get_domain, Dom{}};
static_assert(std::same_as<decltype(get_domain(e)), Dom>);
int main() { return 42; }
