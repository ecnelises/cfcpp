/* cf-test
purpose = "Reject a separator after the hexadecimal prefix."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 0x'1.Fp0; // cf-fail
