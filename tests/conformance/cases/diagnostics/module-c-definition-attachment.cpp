/* cf-test
purpose = "Keep a C linkage declaration in the global module when checking a later definition."
clauses = ["module.unit", "basic.link", "dcl.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module bad_c_definition;

extern "C" {
export int c_mul(int a, int b);
}
int c_mul(int a, int b) { return a * b; } // cf-fail
