/* cf-test
purpose = "A braced pointer array takes the address of its first string."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){const char *p[]={"*"};return p[0][0];}
