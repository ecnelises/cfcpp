/* cf-test
purpose = "Reject adjustment of an unnamed cv-qualified function parameter."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

int call(F); // cf-fail
int main() { return 42; }
