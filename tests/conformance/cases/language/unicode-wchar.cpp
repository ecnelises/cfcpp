/* cf-test
purpose = "The target wchar_t width selects UTF-16 or UTF-32 wide encoding."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){wchar_t a[]=L"😀";if(sizeof(wchar_t)==2)return a[0]==0xd83d&&a[1]==0xde00?42:0;return a[0]==0x1f600?42:0;}
