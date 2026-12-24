/* cf-test
purpose = "Reject a macro named like a standard parameter in a resource query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define limit(n) limit(2)
#if __has_embed("embed.txt" limit(3)) // cf-fail
#endif
