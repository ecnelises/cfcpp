/* cf-test
purpose = "Name an emoji in a UTF-32 character literal."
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
int main(){return U'\N{GRINNING FACE}'==0x1F600?42:0;} // cf-fail
