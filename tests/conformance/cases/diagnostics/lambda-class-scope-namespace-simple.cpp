/* cf-test
purpose = "Reject a simple capture at namespace scope."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
int n = 42;
auto f = [n] { return n; }; // cf-fail
int main() { return f(); }
