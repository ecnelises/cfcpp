/* cf-test
purpose = "A diagnostic after two multibyte letters reports a scalar column."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.identifier"
years = [23,26]
column = 7
*/
int 甲乙🍏; // cf-fail
