/* cf-test
purpose = "Reject nested attribute namespaces."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute(a::b::c) // cf-fail
#endif
