/* cf-test
purpose = "Reject access to a parameter of the enclosing function."
clauses = ["expr.prim.lambda.capture", "basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int f(int n) {
  struct L {
    int x = [&] { return n; }(); // cf-fail
  };
  return L{}.x;
}
int main() { return f(42); }
