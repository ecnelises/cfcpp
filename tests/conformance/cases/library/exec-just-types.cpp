/* cf-test
purpose = "Inspect the tag and decayed result types of a value sender"
clauses = ["exec.just", "exec.cmplsig"]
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
using S = decltype(just(1, 2));
static_assert(sender<S> && sender_in<S> && !dependent_sender<S>);
static_assert(std::same_as<tag_of_t<S>, just_t>);
static_assert(
    std::same_as<value_types_of_t<S>, std::variant<std::tuple<int, int>>>);
int main() { return 42; }
