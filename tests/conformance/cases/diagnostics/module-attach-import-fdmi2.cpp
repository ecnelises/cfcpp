/* cf-test
purpose = "Reject a competing imported function template definition."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdmi2.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fdmi2;
template<class U> int f(U x) { return int(x) + 1; } // cf-fail
