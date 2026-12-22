/* cf-test
purpose = "Unexpected error observers preserve constness and reference category."
clauses = ["expected.un.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
using U = std::unexpected<int>;
static_assert(std::is_same_v<decltype(std::declval<U &>().error()), int &>);
static_assert(
    std::is_same_v<decltype(std::declval<const U &>().error()), const int &>);
static_assert(std::is_same_v<decltype(std::declval<U &&>().error()), int &&>);
static_assert(
    std::is_same_v<decltype(std::declval<const U &&>().error()), const int &&>);
int main() { return 42; }
