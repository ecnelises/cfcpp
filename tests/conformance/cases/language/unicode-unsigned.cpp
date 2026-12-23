/* cf-test
purpose = "Deduce a braced unsigned character array including its terminator."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){unsigned char a[]={"*"};return a[0]+a[1];}
