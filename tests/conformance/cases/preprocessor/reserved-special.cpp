/* cf-test
purpose = "Protect a contextual identifier from macro expansion."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define override // cf-fail
