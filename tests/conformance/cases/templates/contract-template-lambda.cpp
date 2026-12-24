/* cf-test
purpose = "Check a constrained function template, generic lambda and explicitly captured variable."
clauses = ["dcl.contract.func", "expr.prim.lambda", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
constexpr auto f(T n)
  requires(sizeof(T) > 1)
pre(n >= 0) post(x : x > 0) {
  return n + 1;
}
constexpr auto g = [](auto x) pre(x > 0) post(r : r > 0) { return x; };
static_assert(g(42) == 42);
int main() {
  int i = 41;
  auto h = [i](int n) pre(n == i) post(r : r > i) { return n + 1; };
  return h(f(40));
}
