/* cf-test
purpose = "Compare the definition tokens after macro expansion."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-different-macro.cc"]
*/
#define ANSWER 42
inline int result() { return ANSWER; } // cf-fail
