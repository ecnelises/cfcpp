/* cf-test
purpose = "A deleted rvalue target cannot silently select the const lvalue overload"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
struct F {
  int operator()() && = delete;
  int operator()() const & { return 3; }
};
using T = decltype(std::bind_front(F{}));
static_assert(!std::is_invocable_v<T>);
int main() { return 42; }
