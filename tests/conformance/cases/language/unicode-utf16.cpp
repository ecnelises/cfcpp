/* cf-test
purpose = "A supplementary scalar in UTF-16 produces a high and low surrogate."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char16_t a[]=u"😀";return sizeof(a)==6&&a[0]==0xd83d&&a[1]==0xde00&&a[2]==0?42:0;}
