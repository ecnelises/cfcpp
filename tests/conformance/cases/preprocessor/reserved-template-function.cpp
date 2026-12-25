/* cf-test
purpose = "Reject a function-like macro whose name is the template keyword"
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define template(...) template<__VA_ARGS__> // cf-fail
