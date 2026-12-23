/* cf-test
purpose = "Call a nonvirtual constant member on an unspecified object."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct X {
  constexpr int f() const { return 42; }
  int n;
};
int get(X &x) {
  static_assert(x.f() == 42);
  static_assert((&x)->f() == 42);
  return x.f();
}
int main() {
  X x{7};
  return get(x);
}
