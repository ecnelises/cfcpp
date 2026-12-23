/* cf-test
purpose = "Deduction from a bound data member produces a nonthrowing reference result"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct S {
  int n;
};
int main() {
  S s{41};
  std::function_ref f(std::cw<&S::n>, s);
  static_assert(
      std::is_same_v<decltype(f), std::function_ref<int &() noexcept>>);
  ++f();
  return s.n;
}
