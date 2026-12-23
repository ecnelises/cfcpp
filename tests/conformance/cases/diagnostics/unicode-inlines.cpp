/* cf-test
purpose = "Delimited hexadecimal escapes also reject low surrogates."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex"
years = [23,26]
*/
auto c = U'\u{DFFF}'; // cf-fail
