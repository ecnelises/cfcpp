/* cf-test
purpose = "A lambda within a constructor handler can return from its own body."
clauses = ["except.handle", "stmt.return", "expr.prim.lambda"]
mode = "run"
result = 42
*/
int seen;
struct Value {
  Value() try {
    throw 40;
  } catch (int n) {
    seen = [n] { return n + 2; }();
  }
};
int main() {
  try {
    Value v;
  } catch (...) {
    return seen;
  }
  return 1;
}
