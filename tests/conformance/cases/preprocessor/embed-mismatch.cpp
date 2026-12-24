/* cf-test
purpose = "Require matching brackets in an embed parameter."
clauses = ["cpp.embed.gen"]
mode = "diagnose"
code = "E.cpp.embed"
years = [26]
*/
#embed "embed.txt" suffix([}) // cf-fail
