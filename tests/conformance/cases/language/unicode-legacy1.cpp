/* cf-test
purpose = "The C++20 compatibility table admits a spacing diaeresis."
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
int main(){int ¨x=42;return ¨x;} // cf-fail
