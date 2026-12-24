/* cf-test
purpose = "Reject a void value completion"
clauses = ["exec.stopped.opt"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(just() | stopped_as_optional);
static_assert(!sender_in<S>);
static_assert(!sender_in<S, env<>>);
int main() { return 42; }
