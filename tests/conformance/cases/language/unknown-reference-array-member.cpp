/* cf-test
purpose = "Infer a bound from a member array without evaluating its contents."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
template <int N> constexpr int dim(int (&)[N]) { return N; }
struct X {
  int n[2];
};
int f(X &p) {
  constexpr int m = dim(p.n);
  return m + 40;
}
int main() {
  X x{};
  return f(x);
}
