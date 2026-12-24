/* cf-test
purpose = "Disallow defined inside a limit expression."
clauses = ["cpp.embed.param.limit"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#embed "embed.txt" limit(defined(FOO)) // cf-fail
