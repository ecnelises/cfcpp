/* cf-test
purpose = "Require an attribute namespace before a scope operator."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(::nodiscard) // cf-fail
#endif
