/* cf-test
purpose = "Binding a data member returns an lvalue referring to the borrowed object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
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
  std::function_ref<int &()> f(std::cw<&S::n>, s);
  ++f();
  return s.n;
}
