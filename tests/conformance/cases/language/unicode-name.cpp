/* cf-test
purpose = "A named Greek letter and its direct spelling identify the same object."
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
int main(){int \N{GREEK SMALL LETTER LAMDA}=42;return λ;} // cf-fail
