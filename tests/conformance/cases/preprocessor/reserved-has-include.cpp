/* cf-test
purpose = "Protect the inclusion query against undefinition."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __has_include // cf-fail
