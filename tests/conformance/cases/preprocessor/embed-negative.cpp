/* cf-test
purpose = "Reject a negative signed limit."
clauses = ["cpp.embed.param.limit"]
mode = "diagnose"
code = "E.cpp.conditional"
years = [26]
*/
#embed "embed.txt" limit(-1) // cf-fail
