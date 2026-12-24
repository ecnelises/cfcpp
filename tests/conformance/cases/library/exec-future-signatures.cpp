/* cf-test
purpose = "Keep saved value, error and stopped signatures on a future"
clauses = ["exec.spawn.future", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>
#include <utility>
#include <variant>

namespace ex = std::execution;
using namespace ex;
using Token = simple_counting_scope::token;
using Value = decltype(spawn_future(just(42), std::declval<Token>()));
using Error = decltype(spawn_future(just_error(42), std::declval<Token>()));
static_assert(std::same_as<value_types_of_t<Value>,
                           std::variant<std::tuple<int>>>);
static_assert(std::same_as<error_types_of_t<Error>, std::variant<int>>);
static_assert(sends_stopped<Value> && sends_stopped<Error>);
int main() { return 42; }
