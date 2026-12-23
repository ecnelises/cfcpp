/* cf-test
purpose = "A control alias supplies a line feed."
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
int main(){return '\N{LINE FEED}'==10?42:0;} // cf-fail
