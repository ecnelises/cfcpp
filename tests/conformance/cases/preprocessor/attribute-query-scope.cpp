/* cf-test
purpose = "Require an attribute name after its namespace."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(vendor::) // cf-fail
#endif
