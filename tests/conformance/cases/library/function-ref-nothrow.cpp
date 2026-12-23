/* cf-test
purpose = "A potentially throwing target fails nonthrowing wrapper construction"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct T {
  int operator()(int i) { return i; }
};
using F = std::function_ref<int(int) noexcept>;
static_assert(!std::is_constructible_v<F, T &>);
int main() { return 42; }
