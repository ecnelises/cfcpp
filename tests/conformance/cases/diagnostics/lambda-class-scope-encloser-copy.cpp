/* cf-test
purpose = "Reject an implicit read of an enclosing variable with a copy default."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int x = [=] { return n; }(); // cf-fail
  };
  return L{}.x;
}
