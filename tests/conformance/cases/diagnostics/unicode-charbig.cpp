/* cf-test
purpose = "A UTF-16 numeric character escape cannot encode 65536."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.escape"
*/
auto c=u'\x10000'; // cf-fail
