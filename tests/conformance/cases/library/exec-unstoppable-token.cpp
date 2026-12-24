/* cf-test
purpose = "Read a never-stop token in the child environment"
clauses = ["exec.unstoppable", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>
#include <variant>

namespace ex = std::execution;
using namespace ex;
using S = decltype(unstoppable(read_env(std::get_stop_token)));
static_assert(std::same_as<value_types_of_t<S>,
                           std::variant<std::tuple<std::never_stop_token>>>);
int main() { return 42; }
