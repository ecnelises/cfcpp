/* cf-test
purpose = "Require a capture for an ordinary field access."
clauses = ["class.static.mfct", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  int x = 42;
  int f() {
    return [] { return x; }(); // cf-fail
  }
};
int main() { return C{}.f(); }
