/* cf-test
purpose = "An unassigned code point has no XID_Start property."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.identifier"
years = [23,26]
*/
int \u0378; // cf-fail
