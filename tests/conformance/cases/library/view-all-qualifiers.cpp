/* cf-test
purpose = "Return the underlying range with all four cv-ref categories"
clauses = ["range.owning.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
using V = std::vector<int>;
using O = r::owning_view<V>;
static_assert(std::same_as<decltype(std::declval<O &>().base()), V &>);
static_assert(
    std::same_as<decltype(std::declval<const O &>().base()), const V &>);
static_assert(std::same_as<decltype(std::declval<O>().base()), V &&>);
static_assert(
    std::same_as<decltype(std::declval<const O>().base()), const V &&>);
int main() { return 42; }
