/* cf-test
purpose = "A non-breaking space cannot occur within an identifier."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.identifier"
column = 6
*/
int 名 字; // cf-fail
