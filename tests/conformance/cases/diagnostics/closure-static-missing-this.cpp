/* cf-test
purpose = "Require a capture for an explicit use of this."
clauses = ["class.static.mfct", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  static constexpr int answer() { return 42; }
  int x = 1;
  int f() {
    return [] {
      if constexpr (this->answer() == 42) // cf-fail
        return 42;
      else
        return 0;
    }();
  }
};
int main() { return C{}.f(); }
