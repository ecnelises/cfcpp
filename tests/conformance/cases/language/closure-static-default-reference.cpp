/* cf-test
purpose = "Allow an unqualified static call with a reference capture default."
clauses = ["class.static.mfct", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [&] {
      if constexpr (answer() == 42)
        return 42;
      else
        return 0;
    }();
  }
};
int main() { return C{}.f(); }
