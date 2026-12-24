/* cf-test
purpose = "Diagnose an invalid limit in a resource query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.conditional"
years = [26]
*/
#if __has_embed("embed.txt" limit(-1)) // cf-fail
#endif
