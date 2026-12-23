/* cf-test
purpose = "A wide character literal cannot contain two characters starting in C++23."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.character"
years = [23,26]
*/
auto c = L'ab'; // cf-fail
