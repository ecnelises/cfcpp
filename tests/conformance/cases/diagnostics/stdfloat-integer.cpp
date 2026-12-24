/* cf-test
purpose = "A floating-point suffix cannot turn a decimal integer into a floating-point literal."
clauses = ["lex.fcon", "lex.icon"]
mode = "diagnose"
code = "E.literal.suffix"
years = [23, 26]
*/
auto value = 1F64; // cf-fail
