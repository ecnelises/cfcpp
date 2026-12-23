/* cf-test
purpose = "A UTF-16 numeric escape can designate an isolated surrogate code unit."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char16_t a[]=u"\xd800";return a[0]==0xd800?42:0;}
