/* cf-test
purpose = "Reject a static redeclaration that conflicts with an imported function."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fstat.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fstat;
static int f(int x) { return x; } // cf-fail
