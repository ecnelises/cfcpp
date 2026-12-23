/* cf-test
purpose = "Preserve identity through pointer arithmetic that returns to the object."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct X {
  int n;
  constexpr int f() const { return 42; }
};
constexpr int via(X &x) {
  X *p = &x;
  return (p + 1 - 1)->f();
}
void test(X &x) { static_assert(via(x) == 42); }
int main() {
  X x{7};
  test(x);
  return via(x);
}
