/* cf-test
purpose = "Reject odr-use of an enclosing local in the init-capture expression."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int x = [x = n] { return x; }(); // cf-fail
  };
  return L{}.x;
}
