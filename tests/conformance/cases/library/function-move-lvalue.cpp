/* cf-test
purpose = "An lvalue-only callable fails the additional unqualified signature check"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct Fn {
  int operator()() & { return 42; }
};
using F = std::move_only_function<int() &>;
static_assert(std::is_invocable_v<F &> && !std::is_invocable_v<F>);
static_assert(!std::is_constructible_v<std::move_only_function<int()>, Fn>);
int main() {
  F f = Fn{};
  return f();
}
