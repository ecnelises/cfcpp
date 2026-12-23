/* cf-test
purpose = "Expose the result type's promise only when it exists."
clauses = ["coroutine.traits.primary"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct R {
  using promise_type = int;
};
struct S {};
template <class T>
concept Has =
    requires { typename std::coroutine_traits<T, int>::promise_type; };
static_assert(Has<R>);
static_assert(!Has<S>);
static_assert(
    std::is_same_v<std::coroutine_traits<R, int, char>::promise_type, int>);
int main() { return 42; }
