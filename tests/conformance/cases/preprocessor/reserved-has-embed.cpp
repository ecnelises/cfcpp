/* cf-test
purpose = "Reject a macro with the name of the resource query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __has_embed(x) 0 // cf-fail
