/* cf-test
purpose = "Reject a signed exponent with no digits."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 1.0e+; // cf-fail
