/* cf-test
purpose = "Exclude immutable element references from sortable ranges."
clauses = ["sort","alg.req.sortable"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
template <class R>
concept CanSort = requires(R &&r) { std::ranges::sort(r); };
static_assert(!CanSort<const int (&)[3]>);
static_assert(CanSort<int (&)[3]>);
int main() { return 42; }
