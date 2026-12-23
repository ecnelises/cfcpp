/* cf-test
purpose = "The bound of a braced character array includes all code units."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char a[]={"ok"};return sizeof(a)==3 && a[2]==0 ?42:0;}
