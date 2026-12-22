/* cf-test
purpose = "The parameterized C++26 negator can hold a free function target"
clauses = ["func.not.fn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
constexpr bool odd(int n) noexcept { return n % 2 != 0; }
constexpr auto pred = std::not_fn<odd>();
static_assert(pred(42));
int main() { return pred(2) ? 42 : 0; }
