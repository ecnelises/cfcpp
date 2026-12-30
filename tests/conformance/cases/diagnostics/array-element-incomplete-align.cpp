/* cf-test
purpose = "Reject alignof on an array of incomplete elements."
clauses = ["basic.types", "expr.alignof"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
auto a = alignof(S[2]); // cf-fail
int main() { return 42; }
