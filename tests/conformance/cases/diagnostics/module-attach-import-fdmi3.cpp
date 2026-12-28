/* cf-test
purpose = "Match a template with a dependent result type across module boundaries."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdmi3.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fdmi3;
template<class U> U get(U); // cf-fail
