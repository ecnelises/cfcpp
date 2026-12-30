/* cf-test
purpose = "Reject an unknown-bound element hidden in an alias."
clauses = ["dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
struct S;
using A = S[];
using B = A[2]; // cf-fail
int main() { return 42; }
