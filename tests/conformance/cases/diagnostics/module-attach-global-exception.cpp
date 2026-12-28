/* cf-test
purpose = "Compare exception specifications on global template redeclarations after import."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_exception.cppm"]
mode = "diagnose"
code = "E.except.spec"
*/
import attach_global_exception;
template<class U> int f(U); // cf-fail
