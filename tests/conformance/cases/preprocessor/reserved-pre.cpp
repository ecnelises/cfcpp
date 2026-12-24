/* cf-test
purpose = "Reject a macro masking a precondition specifier."
clauses = ["cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef pre // cf-fail
