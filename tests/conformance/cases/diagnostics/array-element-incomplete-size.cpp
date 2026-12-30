/* cf-test
purpose = "Reject sizeof on an array of incomplete elements."
clauses = ["basic.types", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
auto n = sizeof(S[2]); // cf-fail
int main() { return 42; }
