/* cf-test
purpose = "Invoke a bound const member function through the borrowed object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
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
  std::function_ref<int(int) const noexcept> f(std::cw<&S::add>, s);
  return f(2);
}
