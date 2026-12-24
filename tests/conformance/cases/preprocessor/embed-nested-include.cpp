/* cf-test
purpose = "Reject a header query inside a resource limit."
clauses = ["cpp.embed.param.limit"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#embed "embed.txt" limit(__has_include("embed.txt")) // cf-fail
