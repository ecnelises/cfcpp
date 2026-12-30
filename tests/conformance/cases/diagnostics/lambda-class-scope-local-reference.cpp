/* cf-test
purpose = "Reject an explicit reference capture across a local class boundary."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
int main() {
  int n = 42;
  struct L {
    int x = [&n] { return n; }(); // cf-fail
  };
  return L{}.x;
}
