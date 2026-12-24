/* cf-test
purpose = "Protect module from macro expansion."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define module M // cf-fail
