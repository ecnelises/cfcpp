/* cf-test
purpose = "A preceding prefix permits a wider numeric escape in an adjacent string."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){const char16_t*p=u"ab" "\x1234";return p[2]==0x1234?42:0;}
