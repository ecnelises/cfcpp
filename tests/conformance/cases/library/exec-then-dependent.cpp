/* cf-test
purpose = "Propagate a child dependency on the environment"
clauses = ["exec.then", "exec.read.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S =
    decltype(read_env(std::get_stop_token) |
             then([](auto token) noexcept { return token.stop_possible(); }));
static_assert(dependent_sender<S> && sender_in<S, env<>>);
int main() { return 42; }
