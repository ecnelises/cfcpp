/* cf-test
purpose = "Match non-type template parameters when checking attachment."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdiffnt.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fdiffnt;
template<int N> int f(); // cf-fail
