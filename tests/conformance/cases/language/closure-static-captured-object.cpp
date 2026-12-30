/* cf-test
purpose = "Keep a captured copy of the host out of constant evaluation for a static call."
clauses = ["class.static.mfct", "expr.prim.lambda.capture", "expr.const"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [*this] {
      if constexpr (answer() == 42)
        return 42;
      else
        return 0;
    }();
  }
};
int main() { return C{}.f(); }
