/* cf-test
purpose = "A zero length signed character sequence has no elements and preserves its type."
clauses = ["intseq.make", "intseq.intseq"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using List = std::make_integer_sequence<signed char, 0>;
static_assert(std::is_same_v<List, std::integer_sequence<signed char>>);
int main() { return 42 - List::size(); }
