/* cf-test
purpose = "Evaluate an empty conversion and a comma expression in nested parentheses."
clauses = ["expr.cast", "expr.type.conv"]
mode = "run"
result = 42
*/
int main() { return ((void()), 42); }
