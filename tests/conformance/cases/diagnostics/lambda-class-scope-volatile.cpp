/* cf-test
purpose = "Reject reading a volatile local as a constant."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  const volatile int n = 42;
  struct X {
    int x = [&] { return n; }(); // cf-fail
  };
  return X{}.x;
}
