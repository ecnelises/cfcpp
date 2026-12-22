/* cf-test
purpose = "The object forwarded to an rvalue-qualified member preserves its value category in both detection and invocation."
clauses = ["func.require","meta.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Item { int take() && { return 42; } };
using F = decltype(&Item::take);
static_assert(std::is_invocable_v<F, Item>);
static_assert(!std::is_invocable_v<F, Item&>);
static_assert(!std::is_invocable_v<F, const Item>);
static_assert(!std::is_invocable_v<F>);
int main() { return std::invoke(&Item::take, Item{}); }
