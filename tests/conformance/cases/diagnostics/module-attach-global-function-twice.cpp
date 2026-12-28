/* cf-test
purpose = "Reject redefinition of an imported global function template."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_function_twice.cppm"]
mode = "diagnose"
code = "E.template.redecl"
*/
import attach_global_function_twice;
template<class U> int f(U n) { return int(n); } // cf-fail
