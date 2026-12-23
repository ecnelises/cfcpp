/* cf-test
purpose = "An empty view is borrowed and its iterators and data are null"
clauses = ["range.empty.view","range.range"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
constexpr auto s = std::views::empty<int>;
static_assert(r::borrowed_range<decltype(s)>);
static_assert(s.empty() && s.size() == 0);
int main() { return s.data() == nullptr && !s ? 42 : 0; }
