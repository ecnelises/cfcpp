/* cf-test
purpose = "A supplementary scalar occupies four UTF-8 code units."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){const char8_t*p=u8"😀";return p[0]==0xf0&&p[3]==0x80&&p[4]==0?42:0;}
