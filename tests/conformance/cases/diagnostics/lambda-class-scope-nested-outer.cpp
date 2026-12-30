/* cf-test
purpose = "Reject a nested implicit capture through a local class."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int x = [&] { return [&] { return n; }(); }(); // cf-fail
  };
  return L{}.x;
}
