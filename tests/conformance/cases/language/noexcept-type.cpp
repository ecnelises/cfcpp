/* cf-test
purpose = "The exception specification belongs to the function type and conversion may discard noexcept."
clauses = ["except.spec","conv.fctptr","dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
constexpr int f(int n) noexcept { return n; }
using F = decltype(f);
static_assert(std::is_same_v<F, int(int) noexcept>);
static_assert(std::is_same_v<decltype((f)), int(&)(int) noexcept>);
static_assert(std::is_nothrow_invocable_v<F, int>);
static_assert(!std::is_convertible_v<int(*)(int), int(*)(int) noexcept>);
int main() {
    int (*p)(int) = &f;
    return p(42);
}
