/* cf-test
purpose = "Reject code points above the Unicode maximum."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex"
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\U00110000'; // cf-fail
