/* cf-test
purpose = "Expose random access and interoperate with default and unreachable sentinels"
clauses = ["counted.iterator","unreachable.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
using C = std::counted_iterator<int *>;
static_assert(std::random_access_iterator<C>);
static_assert(std::sized_sentinel_for<std::default_sentinel_t, C>);
static_assert(std::sentinel_for<std::unreachable_sentinel_t, C>);
int main() { return 42; }
