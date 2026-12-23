/* cf-test
purpose = "A raw string does not look up an unknown Unicode name."
clauses = ["lex.string","lex.charset"]
mode = "run"
result = 42
*/
int main(){return R"(\N{UNKNOWN})"[0]=='\\'?42:0;}
