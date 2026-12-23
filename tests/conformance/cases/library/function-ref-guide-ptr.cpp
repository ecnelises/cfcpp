/* cf-test
purpose = "A pointer argument may bind a nonthrowing free function by deduction"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
};
int add(const X *p, int i) noexcept { return p->n + i; }
int main() {
  X x{40};
  std::function_ref f(std::cw<add>, &x);
  static_assert(noexcept(f(2)));
  return f(2);
}
