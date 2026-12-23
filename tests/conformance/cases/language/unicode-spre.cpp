/* cf-test
purpose = "The conditional preprocessing evaluator understands named character literals."
clauses = ["lex.charset","cpp.cond","lex.ccon"]
mode = "run"
result = 42
years = [23,26]
*/
#if U'\N{SNOWMAN}' != 0x2603
#error invalid named character
#endif
int main(){return 42;}
