/* cf-test
purpose = "Diagnose a repeated limit in a query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#if __has_embed("embed.txt" limit(2) limit(3)) // cf-fail
#endif
