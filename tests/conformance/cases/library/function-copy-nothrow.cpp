/* cf-test
purpose = "Nonthrowing invocation is preserved in the wrapper type"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct Fn {
  int operator()() const noexcept { return 42; }
};
using F = std::copyable_function<int() const noexcept>;
static_assert(std::is_nothrow_invocable_v<F>);
static_assert(std::is_nothrow_invocable_v<const F &>);
int main() {
  const F f{Fn{}};
  return f();
}
