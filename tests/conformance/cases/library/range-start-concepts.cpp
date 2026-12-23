/* cf-test
purpose = "Classify arrays and references and recover the selected const reference"
clauses = ["range.range","range.refinements"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
using A = int[3];
static_assert(std::ranges::range<A>);
static_assert(std::ranges::common_range<A>);
static_assert(std::ranges::random_access_range<A>);
static_assert(std::ranges::borrowed_range<A &> &&
              !std::ranges::borrowed_range<A>);
static_assert(
    std::same_as<std::ranges::range_reference_t<const A>, const int &>);
int main() { return 42; }
