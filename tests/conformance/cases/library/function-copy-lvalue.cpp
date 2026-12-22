/* cf-test
purpose = "An lvalue-only callable fails the additional unqualified signature check"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct Fn {
  int operator()() & { return 42; }
};
using F = std::copyable_function<int() &>;
static_assert(std::is_invocable_v<F &> && !std::is_invocable_v<F>);
static_assert(!std::is_constructible_v<std::copyable_function<int()>, Fn>);
int main() {
  F f = Fn{};
  return f();
}
