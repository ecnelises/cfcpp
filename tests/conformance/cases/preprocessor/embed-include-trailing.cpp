/* cf-test
purpose = "Reject trailing tokens in a header availability query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#if __has_include("embed.txt" limit(1)) // cf-fail
#endif
