/* cf-test
purpose = "Out-of-order combining marks violate canonical ordering."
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
int main(){int q̀̕=42;return q̀̕;} // cf-fail
