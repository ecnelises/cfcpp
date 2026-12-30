/* cf-test
purpose = "Reject the zero bound before the class is complete."
clauses = ["dcl.array"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
using A = S[0]; // cf-fail
int main() { return 42; }
