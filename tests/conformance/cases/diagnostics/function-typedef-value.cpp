/* cf-test
purpose = "Reject a scalar initializer on a function."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int Op(int);

Op f = 3; // cf-fail
int main() { return 42; }
