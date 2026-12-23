/* cf-test
purpose = "Reject a non-encodable ordinary character literal under N5050."
clauses = ["lex.ccon"]
mode = "diagnose"
[cxx20]
mode = "run"
result = 42
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "diagnose"
code = "E.lex.character"
*/
int main(){return sizeof('é')==sizeof(int)?42:0;} // cf-fail
