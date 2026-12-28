/* cf-test
purpose = "Reject redeclaration of an imported function template even with a renamed template parameter."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdmi.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fdmi;
template<class U> int f(U); // cf-fail
