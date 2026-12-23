/* cf-test
purpose = "A precomposed starter must be decomposed before testing for hidden reordering."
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
int main(){int Ḍ̇=42;return Ḍ̇;} // cf-fail
