/* cf-test
purpose = "Reject unsupported parameters on a directive."
clauses = ["cpp.embed.gen"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#embed "embed.txt" vendor::unknown(12) // cf-fail
