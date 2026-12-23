/* cf-test
purpose = "Check trivial copyability, conversion direction and no-op construction."
clauses = ["coroutine.handle"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct P {};
static_assert(std::is_trivially_copyable_v<std::coroutine_handle<P>>);
static_assert(std::is_trivially_copyable_v<std::coroutine_handle<>>);
static_assert(!std::is_default_constructible_v<std::noop_coroutine_handle>);
static_assert(
    std::is_convertible_v<std::coroutine_handle<P>, std::coroutine_handle<>>);
static_assert(
    !std::is_convertible_v<std::coroutine_handle<>, std::coroutine_handle<P>>);
int main() { return 42; }
