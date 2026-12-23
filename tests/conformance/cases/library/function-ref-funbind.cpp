/* cf-test
purpose = "The initial argument of a free function can be bound to a borrowed object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct S {
  int n;
};
int add(S &x, int v) { return x.n += v; }
int main() {
  S s{40};
  std::function_ref<int(int)> f(std::cw<add>, s);
  return f(2);
}
