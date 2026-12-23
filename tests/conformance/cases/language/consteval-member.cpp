/* cf-test
purpose = "Include the implicit object when evaluating an immediate member."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
struct S {
  int x;
  consteval int f(int n) const { return twice(x + n); }
};
int main() { return S{20}.f(1); }
