/* cf-test
purpose = "Require an identifier after the scope operator."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(x::4) // cf-fail
#endif
