/* cf-test
purpose = "Check the attachment of an imported variable template."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_vtpl.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_vtpl;
template<class U> U v = 42; // cf-fail
