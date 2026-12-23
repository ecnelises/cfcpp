/* cf-test
purpose = "A nested character array is a single aggregate element."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char a[][2]={"*"};return a[0][0];}
