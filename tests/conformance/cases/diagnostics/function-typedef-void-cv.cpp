/* cf-test
purpose = "Reject a parameter of const void type."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
typedef const void V;
int get(V); // cf-fail
int main() { return 42; }
