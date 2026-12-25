/* cf-test
purpose = "The implicit object of a non-const lvalue-qualified member cannot bind to a temporary."
clauses = ["over.match.funcs", "dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Item { int read() & { return 42; } };
int main() { return Item{}.read(); } // cf-fail
