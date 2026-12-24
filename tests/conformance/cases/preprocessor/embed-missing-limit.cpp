/* cf-test
purpose = "Require an expression inside a limit parameter."
clauses = ["cpp.embed.param.limit"]
mode = "diagnose"
code = "E.cpp.conditional"
years = [26]
*/
#embed "embed.txt" limit() // cf-fail
