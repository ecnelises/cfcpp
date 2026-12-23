/* cf-test
purpose = "A UTF-8 character literal requires a single UTF-8 code unit."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
*/
auto c = u8'é'; // cf-fail
