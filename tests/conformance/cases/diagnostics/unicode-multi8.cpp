/* cf-test
purpose = "A UTF-8 literal cannot hold two characters."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
*/
auto c = u8'ab'; // cf-fail
