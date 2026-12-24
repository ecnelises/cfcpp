/* cf-test
purpose = "Reject a number as an attribute token."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(42) // cf-fail
#endif
