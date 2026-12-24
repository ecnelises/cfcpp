/* cf-test
purpose = "Protect the attribute query against undefinition."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __has_cpp_attribute // cf-fail
