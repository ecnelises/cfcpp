/* cf-test
purpose = "A const lvalue-qualified callable with noexcept deduces an unqualified function type"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  long operator()(int n) const & noexcept { return n + 1; }
};
int main() {
  std::function f(F{});
  return f(41);
}
