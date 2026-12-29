/* cf-test
purpose = "Reject adjustment of a named cv-qualified function parameter to a pointer."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

int call(F f); // cf-fail
int main() { return 42; }
