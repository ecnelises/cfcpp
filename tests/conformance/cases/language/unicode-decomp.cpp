/* cf-test
purpose = "A decomposed Latin identifier violates the C++23 NFC requirement."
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
int main(){int é=42;return é;} // cf-fail
