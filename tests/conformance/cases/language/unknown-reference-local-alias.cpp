/* cf-test
purpose = "Use a reference declared in an enclosing local scope."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct A {
  int n;
};
constexpr int answer(const int &) { return 42; }
int main() {
  A x;
  int &r = x.n;
  constexpr int v = answer(r);
  return v;
}
