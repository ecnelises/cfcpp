/* cf-test
purpose = "Omit exceptional completion for a nonthrowing continuation"
clauses = ["exec.then", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(then(just(40), [](int n) noexcept { return n + 2; }));
static_assert(sender_in<S>);
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
