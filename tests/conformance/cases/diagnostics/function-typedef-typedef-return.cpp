/* cf-test
purpose = "Reject a typedef for a function returning a function."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int Op(int);

typedef Op Maker(int); // cf-fail
int main() { return 42; }
