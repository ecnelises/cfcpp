/* cf-test
purpose = "A potentially throwing target fails the noexcept constructor constraint"
clauses = ["func.wrap.move.ctor"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct Fn {
  int operator()() const { return 42; }
};
using F = std::move_only_function<int() const noexcept>;
static_assert(!std::is_constructible_v<F, Fn>);
int main() { return 42; }
