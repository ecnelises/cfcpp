/* cf-test
purpose = "A non-ASCII decimal digit is excluded from XID_Start."
clauses = ["lex.name"]
mode = "diagnose"
[cxx20]
mode = "run"
result = 42
[cxx23]
mode = "diagnose"
code = "E.lex.identifier"
[cxx26]
mode = "diagnose"
code = "E.lex.identifier"
*/
int main(){int ٣times=42;return ٣times;} // cf-fail
