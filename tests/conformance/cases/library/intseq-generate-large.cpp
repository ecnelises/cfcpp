/* cf-test
purpose = "A sequence with 8192 elements supports size in constant evaluation and at runtime."
clauses = ["intseq.make", "intseq.intseq"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using Set = std::make_index_sequence<8192>;
static_assert(Set::size() == 8192);
int main() { return int(Set::size() / 256) + 10; }
