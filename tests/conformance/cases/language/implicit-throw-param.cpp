/* cf-test
purpose = "Initializing a value parameter can throw before entering a nonthrowing callee"
clauses = ["expr.call","expr.unary.noexcept"]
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
void receive(X) noexcept {}
void test(const X &x) {
  static_assert(!noexcept(receive(x)));
  receive(x);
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
