/* cf-test
purpose = "A constexpr conversion function can provide an index sequence length."
clauses = ["intseq.make", "expr.const"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
struct N {
  constexpr operator unsigned() const { return 42; }
};
int main() { return std::make_index_sequence<N{}>::size(); }
