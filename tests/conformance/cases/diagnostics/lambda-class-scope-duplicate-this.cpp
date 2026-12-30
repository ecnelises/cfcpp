/* cf-test
purpose = "Reject duplicate this captures in an initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  int n = 42;
  int m = [this, this] { return n; }(); // cf-fail
};
int main() { return X{}.m; }
