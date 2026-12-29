/* cf-test
purpose = "Reject a function returning a typedef for a function type."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
typedef int Op(int);

Op get(); // cf-fail
int main() { return 42; }
