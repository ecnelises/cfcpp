/* cf-test
purpose = "Aggregate initialization accounts for the potentially throwing copy of a member"
clauses = ["dcl.init.aggr","expr.unary.noexcept"]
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
struct A {
  X x;
};
void test(const X &x) {
  static_assert(!noexcept(A{x}));
  A value{x};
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
