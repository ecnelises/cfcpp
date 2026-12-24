/* cf-test
purpose = "Require an invocation with saved lvalue arguments"
clauses = ["exec.let", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(let_value(just(0), [](int &&) { return just(42); }));
static_assert(!sender_in<S>);
int main() { return 42; }
