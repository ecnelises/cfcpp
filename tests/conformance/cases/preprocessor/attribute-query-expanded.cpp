/* cf-test
purpose = "Validate tokens produced by macro expansion."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define A a b
#if __has_cpp_attribute(A) // cf-fail
#endif
