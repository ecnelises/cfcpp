/* cf-test
purpose = "Keep the original value signature for a nonthrowing bulk operation"
clauses = ["exec.bulk", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(bulk(just(42), seq, 0, [](int, int &) noexcept {}));
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int)>>);
static_assert(std::same_as<completion_signatures_of_t<S, env<>>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
