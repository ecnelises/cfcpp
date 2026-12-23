/* cf-test
purpose = "Resolve a Hangul syllable name."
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
int main(){int \N{HANGUL SYLLABLE GAG}=42;return 각;} // cf-fail
