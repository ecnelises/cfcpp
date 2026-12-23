/* cf-test
purpose = "Respect a program-defined coroutine_traits specialization."
clauses = ["coroutine.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct R {};
struct P {};
template <> struct std::coroutine_traits<R, int> {
  using promise_type = P;
};
static_assert(std::is_same_v<std::coroutine_traits<R, int>::promise_type, P>);
int main() { return 42; }
