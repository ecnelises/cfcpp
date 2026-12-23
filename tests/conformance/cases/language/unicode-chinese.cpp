/* cf-test
purpose = "Use Chinese identifiers for both function and parameter names."
clauses = ["lex.name","lex.charset"]
mode = "run"
result = 42
*/
int 求和(int 甲,int 乙){return 甲+乙;}int main(){return 求和(40,2);}
