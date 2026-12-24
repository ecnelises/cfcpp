/* cf-test
purpose = "Reject a bulk function with missing value parameters"
clauses = ["exec.bulk", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(bulk(just(1), seq, 1, [](int) {}));
static_assert(!sender_in<S, env<>>);
int main() { return 42; }
