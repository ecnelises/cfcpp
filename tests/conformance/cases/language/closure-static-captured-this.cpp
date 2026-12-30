/* cf-test
purpose = "Permit a static constexpr member in an if constexpr condition inside a closure capturing this."
clauses = ["class.static.mfct", "expr.prim.lambda.capture", "stmt.if"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [this] {
      if constexpr (answer() == 42)
        return 42;
      else
        return 0;
    }();
  }
};
int main() { return C{}.f(); }
