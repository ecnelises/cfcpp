/* cf-test
purpose = "Require an infallible start scheduler in the environment"
clauses = ["exec.affine"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using A = decltype(affine(just(42)));
static_assert(!sender_in<A, env<>>);
static_assert(!sender_in<A, prop<get_start_scheduler_t, parallel_scheduler>>);
static_assert(sender_in<A, prop<get_start_scheduler_t, inline_scheduler>>);
int main() { return 42; }
