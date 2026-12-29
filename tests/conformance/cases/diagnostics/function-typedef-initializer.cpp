/* cf-test
purpose = "Reject a braced initializer on a function."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int);

F f = {}; // cf-fail
int main() { return 42; }
