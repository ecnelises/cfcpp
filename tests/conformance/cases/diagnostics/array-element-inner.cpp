/* cf-test
purpose = "Reject an unknown inner bound even when the element class is incomplete."
clauses = ["dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
struct S;
using A = S[3][]; // cf-fail
int main() { return 42; }
