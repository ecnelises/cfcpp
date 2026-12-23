/* cf-test
purpose = "A supplementary scalar does not fit a UTF-16 character literal."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
*/
auto c = u'😀'; // cf-fail
