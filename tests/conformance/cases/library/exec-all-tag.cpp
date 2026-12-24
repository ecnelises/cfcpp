/* cf-test
purpose = "Inspect the tag of a join sender"
clauses = ["exec.when.all", "exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(when_all(just(42), just()));
static_assert(std::same_as<tag_of_t<S>, when_all_t>);
int main() { return 42; }
