/* cf-test
purpose = "Derive stopped and error completions for an awaitable"
clauses = ["exec.awaitable", "exec.getcomplsigs"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <coroutine>
#include <exception>
#include <execution>
#include <variant>

namespace ex = std::execution;
using namespace ex;
static_assert(sender<std::suspend_never> && sender_in<std::suspend_never>);
static_assert(sends_stopped<std::suspend_never>);
static_assert(std::same_as<error_types_of_t<std::suspend_never>,
                           std::variant<std::exception_ptr>>);
int main() { return 42; }
