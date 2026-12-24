/* cf-test
purpose = "Compute a common domain from distinct domain lists"
clauses = ["exec.domain.indeterminate"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
struct A {};
struct B {};
using L = indeterminate_domain<A, B>;
static_assert(
    std::same_as<std::common_type_t<L, indeterminate_domain<B, A>>, L>);
static_assert(std::same_as<std::common_type_t<indeterminate_domain<>, A>, A>);
int main() { return 42; }
