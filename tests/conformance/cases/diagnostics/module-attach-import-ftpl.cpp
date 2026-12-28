/* cf-test
purpose = "Match a function template with renamed parameters before comparing module attachment."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_ftpl.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_ftpl;
template<class U> int twice(U n) { return n * 2; } // cf-fail
