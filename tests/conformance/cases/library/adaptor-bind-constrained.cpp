/* cf-test
purpose = "A nonthrowing bound call preserves noexcept and rejects too few arguments"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
constexpr int add(int a, int b) noexcept { return a + b; }
constexpr auto f = std::bind_front(add, 40);
static_assert(noexcept(f(2)));
static_assert(!std::is_invocable_v<decltype(f)>);
int main() { return f(2); }
