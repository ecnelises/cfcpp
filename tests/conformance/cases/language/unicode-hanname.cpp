/* cf-test
purpose = "Look up a unified ideograph by its exact Unicode name."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
[cxx20]
mode = "diagnose"
code = "E.lex.unicode.version"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
int main(){int \N{CJK UNIFIED IDEOGRAPH-4E2D}=42;return 中;} // cf-fail
