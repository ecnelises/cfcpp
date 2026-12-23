/* cf-test
purpose = "An uppercase universal character escape cannot use braces."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex"
*/
auto c = U'\U{1f600}'; // cf-fail
