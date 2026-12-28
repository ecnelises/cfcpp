/* cf-test
purpose = "Reject a different alias target on a global alias template redeclaration."
clauses = ["module.unit", "basic.link", "temp.alias"]
units = ["units/attach_global_alias_conflict.cppm"]
mode = "diagnose"
code = "E.template.redecl"
*/
import attach_global_alias_conflict;
template<class U> using X = U *; // cf-fail
