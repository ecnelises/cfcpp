/* cf-test
purpose = "Distinguish direct nonvirtual calls from virtual dispatch on a fresh object."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  constexpr int f() const { return 42; }
  virtual constexpr int g() const { return 2; }
};
void test(S &x) {
  static_assert(x.f() == 42);
  static_assert(S{}.g() == 2);
}
int main() {
  S x;
  test(x);
  return x.f();
}
