/* cf-test
purpose = "Negation of a nonthrowing function is usable in constant evaluation and preserves noexcept"
clauses = ["func.not.fn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
constexpr bool odd(int n) noexcept { return n % 2 != 0; }
constexpr auto pred = std::not_fn(odd);
static_assert(noexcept(pred(2)));
static_assert(pred(42));
int main() { return pred(42) ? 42 : 2; }
