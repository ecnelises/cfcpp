/* cf-test
purpose = "Derive the completion signatures of a nonthrowing inner operation"
clauses = ["exec.let", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(let_value(just(1), [](int &i) noexcept { return just(i); }));
static_assert(sender_in<S>);
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
