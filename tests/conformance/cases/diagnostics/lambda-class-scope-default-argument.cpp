/* cf-test
purpose = "Reject a capture default in a free function default argument."
clauses = ["expr.prim.lambda.capture", "dcl.fct.default"]
mode = "diagnose"
code = "E.lambda.capture"
*/
int f(int i = [&] { return 42; }()) { return i; } // cf-fail
int main() { return f(); }
