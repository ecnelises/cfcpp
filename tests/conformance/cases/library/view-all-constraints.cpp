/* cf-test
purpose = "Exclude temporary initializer lists and nonmovable const containers"
clauses = ["range.all","range.refinements"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
static_assert(
    !std::invocable<decltype(std::views::all), std::initializer_list<int>>);
static_assert(
    !std::invocable<decltype(std::views::all), const std::vector<int>>);
static_assert(std::same_as<std::views::all_t<std::vector<int> &>,
                           r::ref_view<std::vector<int>>>);
int main() { return 42; }
