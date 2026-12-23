/* cf-test
purpose = "Decomposed Hangul jamo would compose to a syllable."
clauses = ["lex.name"]
mode = "diagnose"
[cxx20]
mode = "run"
result = 42
[cxx23]
mode = "diagnose"
code = "E.lex.identifier.nfc"
[cxx26]
mode = "diagnose"
code = "E.lex.identifier.nfc"
*/
int main(){int 가=42;return 가;} // cf-fail
