/* cf-test
purpose = "Classify a pointer interval as a borrowed contiguous view"
clauses = ["range.subrange","range.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
using S = r::subrange<int *>;
static_assert(r::view<S>);
static_assert(r::borrowed_range<S>);
static_assert(r::contiguous_range<S>);
int main() { return 42; }
