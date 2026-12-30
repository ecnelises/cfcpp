/* cf-test
purpose = "Check a static assertion independently of an ordinary field read."
clauses = ["class.static.mfct", "expr.prim.lambda.capture", "dcl.pre"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [this] {
      static_assert(answer() == 42);
      return x + 41;
    }();
  }
};
int main() { return C{}.f(); }
