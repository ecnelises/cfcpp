/* cf-test
purpose = "Parse nested parentheses around a value-initialization."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return ((int())) == 0 ? 42 : 1; }
