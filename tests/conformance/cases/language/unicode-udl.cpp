/* cf-test
purpose = "A Unicode suffix selects the cooked integer literal operator."
clauses = ["lex.name","lex.ppnumber","lex.ext"]
mode = "run"
result = 42
*/
constexpr unsigned long long operator""_秒(unsigned long long x){return 2*x;}
int main(){return 21_\u79D2;}
