/* cf-test
purpose = "A finite const repetition is random access, common and non-borrowed"
clauses = ["range.repeat.view","range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
using R = std::ranges::repeat_view<int, int>;
static_assert(std::ranges::view<R> &&
              std::ranges::random_access_range<const R> &&
              std::ranges::common_range<R> && !std::ranges::borrowed_range<R>);
int main() { return 42; }
