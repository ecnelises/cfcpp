/* cf-test
purpose = "Require a binary exponent on a hexadecimal floating literal."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 0x1.25; // cf-fail
