/* cf-test
purpose = "Reject a likelihood argument even on a case label"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
*/
void f(int n) { switch (n) { [[likely()]] case 1: break; } } // cf-fail
