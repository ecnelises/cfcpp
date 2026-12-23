/* cf-test
purpose = "Reject an unknown character name inside an identifier."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \N{NAME DOES NOT EXIST}; // cf-fail
