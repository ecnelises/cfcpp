/* cf-test
purpose = "Reject an enum-base in an elaborated reference."
clauses = ["dcl.type.elab", "dcl.enum"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum E : int { v = 42 };
enum E : int x = v; // cf-fail
int main() { return x; }
