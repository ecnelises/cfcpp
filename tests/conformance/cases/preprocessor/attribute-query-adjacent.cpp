/* cf-test
purpose = "Reject adjacent attribute identifiers in a query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(foo bar) // cf-fail
#endif
