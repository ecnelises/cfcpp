/* cf-test
purpose = "Require parentheses after the include query operator."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_include // cf-fail
#endif
