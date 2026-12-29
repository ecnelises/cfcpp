/* cf-test
purpose = "Reject a cv-qualified free function."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

F f; // cf-fail
int main() { return 42; }
