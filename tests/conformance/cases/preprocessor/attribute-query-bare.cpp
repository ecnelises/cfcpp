/* cf-test
purpose = "Require parentheses after the attribute query operator."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute // cf-fail
#endif
