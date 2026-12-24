/* cf-test
purpose = "Diagnose a repeated embed parameter."
clauses = ["cpp.embed.param.prefix"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#embed "embed.txt" prefix() prefix(1,) // cf-fail
