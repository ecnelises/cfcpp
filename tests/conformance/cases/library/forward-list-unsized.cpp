/* cf-test
purpose = "Model forward_range without requiring sized_range."
clauses = ["forward.list.overview"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.overview"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <ranges>
using L = std::forward_list<int>;
static_assert(std::ranges::forward_range<L> && !std::ranges::sized_range<L>);
int main() { return 42; }
