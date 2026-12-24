/* cf-test
purpose = "Disallow defined inside the limit of a resource query."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#if __has_embed("embed.txt" limit(defined(FOO))) // cf-fail
#endif
