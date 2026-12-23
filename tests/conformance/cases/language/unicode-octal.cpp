/* cf-test
purpose = "A delimited octal character escape requires C++23."
clauses = ["lex.ccon"]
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
int main(){return '\o{052}';} // cf-fail
