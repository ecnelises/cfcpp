/* cf-test
purpose = "Reject a separator before exponent digits."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 1e+'2; // cf-fail
