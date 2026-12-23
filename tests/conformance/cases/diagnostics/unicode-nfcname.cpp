/* cf-test
purpose = "Check canonical form after substituting named characters."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.identifier.nfc"
years = [23,26]
column = 5
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int e\N{COMBINING ACUTE ACCENT}; // cf-fail
