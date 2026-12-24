/* cf-test
purpose = "Fall back to the default domain without a scheduler"
clauses = ["exec.get.domain"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
static_assert(std::same_as<decltype(get_domain(env<>{})), default_domain>);
int main() { return 42; }
