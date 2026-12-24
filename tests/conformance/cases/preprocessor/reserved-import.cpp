/* cf-test
purpose = "Protect import from undefinition."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#undef import // cf-fail
