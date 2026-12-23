/* cf-test
purpose = "Named characters obey the ban on escaped basic letters in identifiers."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.unicode.basic"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \N{LATIN CAPITAL LETTER A}; // cf-fail
