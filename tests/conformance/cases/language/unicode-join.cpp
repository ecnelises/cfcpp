/* cf-test
purpose = "A later adjacent prefix determines the width of a preceding numeric escape."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){const char16_t*p="\x1234" u"*";return p[0]==0x1234?p[1]:0;}
