/* cf-test
purpose = "Reject a typedef-name in an unqualified elaborated reference."
clauses = ["dcl.type.elab", "dcl.typedef"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum E { v };
using A = E;
enum A e; // cf-fail
int main() { return 42; }
