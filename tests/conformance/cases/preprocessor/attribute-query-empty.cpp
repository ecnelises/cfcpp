/* cf-test
purpose = "Require an attribute token after expansion."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#if __has_cpp_attribute() // cf-fail
#endif
