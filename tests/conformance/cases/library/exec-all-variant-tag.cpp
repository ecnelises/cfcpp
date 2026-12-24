/* cf-test
purpose = "Inspect a variant join before domain transformation"
clauses = ["exec.when.all", "exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(when_all_with_variant(just(42), just()));
static_assert(std::same_as<tag_of_t<S>, when_all_with_variant_t>);
static_assert(sender_in<S>);
int main() { return 42; }
