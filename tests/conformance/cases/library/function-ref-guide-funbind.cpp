/* cf-test
purpose = "Deduction removes the bound first parameter of a free function"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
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
  std::function_ref f(std::cw<add>, s);
  return f(2);
}
