/* cf-test
purpose = "Compare pointer parameter patterns in a function template redeclaration after import."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdmi4.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fdmi4;
template<class U> int f(U *); // cf-fail
