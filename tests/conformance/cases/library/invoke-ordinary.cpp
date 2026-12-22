/* cf-test
purpose = "Invocation preserves references, invokes ordinary functions and supports void results."
clauses = ["func.invoke","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
constexpr int sum(int a, int b) noexcept { return a + b; }
void increment(int& n) { ++n; }
static_assert(std::invoke(sum, 20, 22) == 42);
static_assert(noexcept(std::invoke(sum, 1, 2)));
int main() {
    int x = 20;
    std::invoke(increment, x);
    return std::invoke([](int n) { return n*2; }, x);
}
