/* cf-test
purpose = "Reject a global C++ function definition after a declaration in the named module."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_rev;
int f(int);
extern "C++" int f(int x) { return x; } // cf-fail
