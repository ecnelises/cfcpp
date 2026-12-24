/* cf-test
purpose = "Reject a function that does not return a sender"
clauses = ["exec.let", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(let_value(just(0), [](int) { return 42; }));
static_assert(!sender_in<S>);
int main() { return 42; }
