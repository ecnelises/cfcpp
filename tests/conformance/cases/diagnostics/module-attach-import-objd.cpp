/* cf-test
purpose = "Reject an extern redeclaration of a variable from a named module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_objd.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_objd;
extern int x; // cf-fail
