/* cf-test
purpose = "A bound member function deduction guide preserves its nonthrowing specification"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct S {
  int n;
  int add(int i) const noexcept { return n + i; }
};
int main() {
  S s{40};
  std::function_ref f(std::cw<&S::add>, s);
  static_assert(noexcept(f(2)));
  return f(2);
}
