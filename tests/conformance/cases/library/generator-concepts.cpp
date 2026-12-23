/* cf-test
purpose = "Require a non-const single-pass view yielding rvalue references."
clauses = ["coro.generator.class"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
using G = std::generator<int>;
static_assert(std::ranges::view<G>);
static_assert(std::ranges::input_range<G>);
static_assert(!std::ranges::forward_range<G>);
static_assert(!std::ranges::range<const G>);
static_assert(std::same_as<std::ranges::range_reference_t<G>, int &&>);
int main() { return 42; }
