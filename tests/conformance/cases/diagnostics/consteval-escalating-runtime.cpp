/* cf-test
purpose = "Require constant arguments after escalation of a function template."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> constexpr int f(T t) { return twice(t); }
int main() {
  int n = 21;
  return f(n); // cf-fail
}
