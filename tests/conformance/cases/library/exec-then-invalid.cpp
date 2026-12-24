/* cf-test
purpose = "Reject an invalid invocation when determining completion signatures"
clauses = ["exec.then", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(then(just(4), []() {}));
static_assert(sender<S>);
static_assert(!sender_in<S>);
static_assert(!dependent_sender<S>);
int main() { return 42; }
