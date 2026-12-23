/* cf-test
purpose = "Recognize an approved Unicode correction alias."
clauses = ["lex.charset","lex.ccon"]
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
int main(){return U'\N{LATIN CAPITAL LETTER GHA}'==0x1a2?42:0;} // cf-fail
