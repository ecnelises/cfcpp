/* cf-test
purpose = "Reject a call expression as an attribute token."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(deprecated(42)) // cf-fail
#endif
