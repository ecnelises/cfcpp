/* cf-test
purpose = "Reject a copy capture default in a namespace initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
auto f = [=] { return 42; }; // cf-fail
int main() { return f(); }
