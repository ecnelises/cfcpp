/* cf-test
purpose = "Include stopped in the set of possible completions"
clauses = ["exec.associate", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using S =
    decltype(associate(just(42), std::declval<simple_counting_scope::token>()));
static_assert(sender_in<S> && sends_stopped<S> && std::copy_constructible<S>);
int main() { return 42; }
