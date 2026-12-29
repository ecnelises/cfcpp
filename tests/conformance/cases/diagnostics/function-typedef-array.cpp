/* cf-test
purpose = "Reject an array of functions."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.array"
*/
typedef int Op(int);

Op ops[3]; // cf-fail
int main() { return 42; }
