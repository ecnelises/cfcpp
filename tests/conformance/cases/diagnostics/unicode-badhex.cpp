/* cf-test
purpose = "CJK names have canonical uppercase hexadecimal suffixes without extra zeros."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\N{CJK UNIFIED IDEOGRAPH-04E00}'; // cf-fail
