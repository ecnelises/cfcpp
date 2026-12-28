/* cf-test
purpose = "Reject defining an imported variable in the global module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_obj.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_obj;
int x = 42; // cf-fail
