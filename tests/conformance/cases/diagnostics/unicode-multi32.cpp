/* cf-test
purpose = "A UTF-32 literal cannot hold two characters."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
*/
auto c = U'ab'; // cf-fail
