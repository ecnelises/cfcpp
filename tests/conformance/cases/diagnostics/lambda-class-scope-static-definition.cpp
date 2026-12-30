/* cf-test
purpose = "Keep a static member definition outside the permitted scope."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  static int n;
};
int X::n = [=] { return 42; }(); // cf-fail
int main() { return X::n; }
