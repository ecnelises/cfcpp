/* cf-test
purpose = "Pointer distance accepts reverse ranges and next can advance negatively"
clauses = ["iterator.operations"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
constexpr int a[]{40, 2};
static_assert(std::distance(a + 2, a) == -2);
int main() { return *std::prev(a + 2) + *std::next(a + 1, -1); }
