/* cf-test
purpose = "Reject a macro masking a postcondition specifier."
clauses = ["cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define post(...) // cf-fail
