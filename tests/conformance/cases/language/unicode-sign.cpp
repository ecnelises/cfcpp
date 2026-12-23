/* cf-test
purpose = "Conditional preprocessing agrees with the signedness of plain char."
clauses = ["lex.ccon","cpp.cond"]
mode = "run"
result = 42
*/
#if '\xff' == -1
static_assert(char(-1)<0);
#else
static_assert(char(-1)>0);
#endif
int main(){return 42;}
