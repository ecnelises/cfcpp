/* cf-test
purpose = "Use an immediate constructor inside a runtime call of a constexpr function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
struct S {
  int n;
  consteval S(int x) : n(twice(x)) {}
};
constexpr int run(int i) {
  S s(20);
  return s.n + i;
}
int main() { return run(2); }
