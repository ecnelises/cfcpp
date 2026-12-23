/* cf-test
purpose = "Zero-initialize a larger UTF-16 array past its terminator."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){char16_t a[5]=u"*";return a[0]+a[2]+a[4];}
