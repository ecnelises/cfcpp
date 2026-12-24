/* cf-test
purpose = "Reject redefining the same feature date."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __cpp_modules 201907L // cf-fail
