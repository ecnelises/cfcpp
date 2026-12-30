/* cf-test
purpose = "Reject a reference capture default in a namespace initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
int n = [&] { return 42; }(); // cf-fail
int main() { return n; }
