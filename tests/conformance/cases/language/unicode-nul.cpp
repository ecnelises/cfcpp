/* cf-test
purpose = "Preserve each embedded zero and add one final terminator."
clauses = ["dcl.init.string","lex.string"]
mode = "run"
result = 42
*/
int main(){const auto p=u"\0*" u"\0";return p[0]+p[1]+p[2]+p[3];}
