/* cf-test
purpose = "Count reference, array, void and function types in an index sequence."
clauses = ["intseq.make", "temp.variadic"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using I =
    std::index_sequence_for<int, const int &, int[3], void, double(double)>;
static_assert(std::is_same_v<I, std::index_sequence<0, 1, 2, 3, 4>>);
int main() { return 37 + I::size(); }
