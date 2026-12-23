/* cf-test
purpose = "Treat backslashes in raw deletion strings as literal characters"
clauses = ["dcl.fct.def.delete","lex.string.uneval"]
mode = "run"
result = 42
years = [26]
*/
void f() = delete(R"(\x41)"
                  "\u03b1");
int main() { return 42; }
