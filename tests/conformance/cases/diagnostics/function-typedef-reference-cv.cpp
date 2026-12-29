/* cf-test
purpose = "Reject references to cv-qualified functions."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

using R = F &; // cf-fail
int main() { return 42; }
