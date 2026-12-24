/* cf-test
purpose = "A spliced member function can be called or addressed"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int v;
  int f(int n) const { return n + v; }
};
constexpr auto r = ^^S::f;
int main() {
  S s{22};
  auto p = &[:r:];
  return (s.*p)(10) + s.[:r:](-12);
}
