/* cf-test
purpose = "A nonthrowing constructor taking by value does not hide a throwing implicit argument copy"
clauses = ["except.spec","expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Bad {
  Bad() = default;
  Bad(const Bad &) { throw 42; }
};
struct X {
  Bad b;
};
struct Out {
  Out(X) noexcept {}
};
void test(const X &x) {
  static_assert(!noexcept(Out(x)));
  Out a(x);
}
int main() {
  X x;
  try {
    test(x);
  } catch (int n) {
    return n;
  }
  return 0;
}
