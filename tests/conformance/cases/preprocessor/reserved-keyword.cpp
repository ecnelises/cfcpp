/* cf-test
purpose = "Reject a keyword as a macro name."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define private public // cf-fail
