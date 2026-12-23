/* cf-test
purpose = "A UTF-16 literal cannot hold two characters."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
*/
auto c = u'ab'; // cf-fail
