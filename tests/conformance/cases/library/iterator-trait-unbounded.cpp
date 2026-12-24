/* cf-test
purpose = "Compare counted iterators with an associated unreachable sentinel."
clauses = ["iterator.traits", "incrementable.traits", "readable.traits", "counted.iterator", "unreachable.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>

using Sequence = std::ranges::iota_view<int, std::unreachable_sentinel_t>;
using It = decltype(Sequence(0).begin());
using Counted = std::counted_iterator<It>;
static_assert(std::weakly_incrementable<Counted>);
static_assert(std::sentinel_for<std::unreachable_sentinel_t, Counted>);
static_assert(std::equality_comparable<Counted>);
static_assert(std::same_as<std::iter_value_t<Counted>, int>);
static_assert(
    std::same_as<std::iter_difference_t<Counted>, std::iter_difference_t<It>>);

int main() { return 42; }
