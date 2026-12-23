/* cf-test
purpose = "Store BMP and supplementary code points in consecutive UTF-32 elements."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){auto p=U"中😀";return p[0]==0x4e2d&&p[1]==0x1f600?42:0;}
