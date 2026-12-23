/* cf-test
purpose = "The delimited universal character spelling is available from C++23."
clauses = ["lex.name","lex.charset"]
mode = "diagnose"
[cxx20]
mode = "diagnose"
code = "E.lex"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
int main(){int \u{1d6cc}=42;return 𝛌;} // cf-fail
