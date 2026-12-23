/* cf-test
purpose = "Reject a void expression as an ellipsis argument"
clauses = ["expr.call"]
mode = "diagnose"
code = "E.va.argument"
*/
#include <cstdarg>
void g() {}
int f(...) { return 42; }
int main() { return f(g()); } // cf-fail
