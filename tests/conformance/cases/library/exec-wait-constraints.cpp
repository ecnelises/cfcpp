/* cf-test
purpose = "Require a single value completion signature for sync_wait"
clauses = ["exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
static_assert(!std::is_invocable_v<std::this_thread::sync_wait_t,
                                   decltype(just_stopped())>);
int main() { return 42; }
