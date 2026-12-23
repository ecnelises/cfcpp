/* cf-test
purpose = "Expose the static empty observer of single_view in C++26"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
namespace r = std::ranges;
static_assert(!r::single_view<int>::empty());
int main() { return 42; }
