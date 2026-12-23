/* cf-test
purpose = "Recognize the alternate name for the byte order mark."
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
int main(){return U'\N{BYTE ORDER MARK}'==0xfeff?42:0;} // cf-fail
