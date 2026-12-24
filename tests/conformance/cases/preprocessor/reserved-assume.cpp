/* cf-test
purpose = "Protect the assume attribute beginning with C++23."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
years = [23, 26]
*/
#define assume(...) // cf-fail
