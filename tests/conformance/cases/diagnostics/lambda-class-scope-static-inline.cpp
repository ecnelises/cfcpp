/* cf-test
purpose = "A static data member initializer cannot supply a capture default."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  inline static int n = [&] { return 42; }(); // cf-fail
};
int main() { return X::n; }
