/* cf-test
purpose = "Reject a definition of an imported function attached to a different module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_func.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_func;
int f(int x) { return x; } // cf-fail
