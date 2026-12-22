/* cf-test
purpose = "A potentially throwing target fails the noexcept constructor constraint"
clauses = ["func.wrap.copy.ctor"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct Fn {
  int operator()() const { return 42; }
};
using F = std::copyable_function<int() const noexcept>;
static_assert(!std::is_constructible_v<F, Fn>);
int main() { return 42; }
