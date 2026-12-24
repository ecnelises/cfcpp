/* cf-test
purpose = "Reject a macro named after a standard attribute."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define nodiscard // cf-fail
