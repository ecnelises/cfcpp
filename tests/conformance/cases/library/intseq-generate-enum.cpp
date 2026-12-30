/* cf-test
purpose = "An explicitly converted scoped enumerator can specify an index sequence length."
clauses = ["intseq.make", "expr.const"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
enum class E : unsigned { n = 42 };
using List = std::make_index_sequence<static_cast<unsigned>(E::n)>;
int main() { return List::size(); }
