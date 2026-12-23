/* cf-test
purpose = "A numeric escape can emit a raw byte into a UTF-8 string."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char8_t a[]=u8"\xff";return a[0]==255?42:0;}
