/* cf-test
purpose = "A conditional preprocessing expression rejects disallowed Unicode aliases."
clauses = ["lex.charset","cpp.cond","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","cpp.cond","lex.ccon","lex.universal.char"]
*/
#if U'\N{NUL}' != 0 // cf-fail
#endif
