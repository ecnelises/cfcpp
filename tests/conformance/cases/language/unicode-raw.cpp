/* cf-test
purpose = "Backslashes resembling named escapes are preserved in raw string literals."
clauses = ["lex.string","lex.charset"]
mode = "run"
result = 42
*/
int main(){return sizeof(R"(\N{SUN})")==8?42:0;}
