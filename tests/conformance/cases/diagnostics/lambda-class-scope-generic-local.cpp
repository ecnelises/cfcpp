/* cf-test
purpose = "Reject an implicit capture by a generic lambda after substitution."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct X {
    int x = [&](auto i) { return i + n; }(0); // cf-fail
  };
  return X{}.x;
}
