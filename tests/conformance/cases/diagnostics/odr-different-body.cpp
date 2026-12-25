/* cf-test
purpose = "An inline function cannot have a different return expression in another source unit."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-different-body.cc"]
*/
inline int result() { return 42; } // cf-fail
