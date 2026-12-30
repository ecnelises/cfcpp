/* cf-test
purpose = "Evaluate a constexpr function as an unsigned sequence length."
clauses = ["intseq.make", "expr.const"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
constexpr unsigned f(int n) { return n * 2; }
using List = std::make_integer_sequence<unsigned, f(21)>;
int main() { return List::size(); }
