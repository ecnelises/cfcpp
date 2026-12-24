/* cf-test
purpose = "Require a nonempty token after macro expansion."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define A
#if __has_cpp_attribute(A) // cf-fail
#endif
