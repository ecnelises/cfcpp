/* cf-test
purpose = "Whitespace before an opening parenthesis makes a macro object-like."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define unlikely (x) // cf-fail
