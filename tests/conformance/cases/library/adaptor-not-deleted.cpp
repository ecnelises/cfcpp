/* cf-test
purpose = "A deleted rvalue call cannot fall back to a const lvalue call through negation"
clauses = ["func.not.fn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  bool operator()() && = delete;
  bool operator()() const & { return false; }
};
using T = decltype(std::not_fn(F{}));
static_assert(!std::is_invocable_v<T>);
int main() { return 42; }
