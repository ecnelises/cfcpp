/* cf-test
purpose = "Require completeness for value-initialized const elements."
clauses = ["dcl.array", "dcl.init"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
const S a[2] = {}; // cf-fail
int main() { return 42; }
