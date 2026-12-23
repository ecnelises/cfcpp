/* cf-test
purpose = "Reject a separator adjacent to the decimal point."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.floating"
*/
auto value = 1.'5; // cf-fail
