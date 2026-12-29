/* cf-test
purpose = "Reject an exception specification detached from a parameter list."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int);

F f noexcept; // cf-fail
int main() { return 42; }
