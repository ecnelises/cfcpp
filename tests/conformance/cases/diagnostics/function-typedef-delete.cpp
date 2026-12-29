/* cf-test
purpose = "Reject a deleted definition without a function declarator."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int);

F f = delete; // cf-fail
int main() { return 42; }
