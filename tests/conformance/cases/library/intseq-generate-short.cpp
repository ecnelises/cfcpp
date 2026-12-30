/* cf-test
purpose = "Generate consecutive short values beginning at zero."
clauses = ["intseq.make", "intseq.intseq"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using List = std::make_integer_sequence<short, 4>;
static_assert(std::is_same_v<List, std::integer_sequence<short, 0, 1, 2, 3>>);
int main() { return 38 + List::size(); }
