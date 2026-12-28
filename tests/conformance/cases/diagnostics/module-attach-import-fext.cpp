/* cf-test
purpose = "Reject a global linkage specification for an imported named function."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fext.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fext;
extern "C++" int f(int); // cf-fail
