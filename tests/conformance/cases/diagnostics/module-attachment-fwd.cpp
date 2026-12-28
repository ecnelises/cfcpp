/* cf-test
purpose = "Reject a definition attached to a named module after a global C++ function declaration."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_fwd;
extern "C++" int f(int);
int f(int x) { return x; } // cf-fail
