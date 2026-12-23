/* cf-test
purpose = "Check the move-only input iterator traits and the void postfix increment."
clauses = ["coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <ranges>
using G = std::generator<int>;
using I = std::ranges::iterator_t<G>;
static_assert(std::input_iterator<I> && !std::copyable<I> && std::movable<I>);
static_assert(std::same_as<decltype(std::declval<I &>()++), void>);
static_assert(std::same_as<decltype(*std::declval<I &>()), int &&>);
int main() { return 42; }
