/* cf-test
purpose = "Initialize signed char elements from ordinary literal bytes."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){signed char a[]="*";return a[0];}
