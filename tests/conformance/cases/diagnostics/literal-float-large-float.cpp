/* cf-test
purpose = "Reject a hexadecimal floating literal that overflows binary32."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 0x1p128f; // cf-fail
