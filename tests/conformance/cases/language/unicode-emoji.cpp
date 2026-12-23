/* cf-test
purpose = "C++20 allows this emoji but XID_Start excludes it."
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
int main(){int 🍎=42;return 🍎;} // cf-fail
