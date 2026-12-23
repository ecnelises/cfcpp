/* cf-test
purpose = "Reject a decimal floating literal that overflows binary64."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 1e500; // cf-fail
