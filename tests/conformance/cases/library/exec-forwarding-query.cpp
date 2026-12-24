/* cf-test
purpose = "Use the default never-stop token and query forwarding rules"
clauses = ["exec.fwd.env", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
static_assert(std::forwarding_query(std::get_allocator));
static_assert(std::forwarding_query(std::get_stop_token));
static_assert(!std::forwarding_query(ex::get_env));
static_assert(std::same_as<std::stop_token_of_t<int>, std::never_stop_token>);
static_assert(!std::get_stop_token(12).stop_requested());
int main() { return 42; }
