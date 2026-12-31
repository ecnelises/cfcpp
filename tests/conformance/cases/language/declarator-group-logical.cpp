/* cf-test
purpose = "Use a binary-only operator after a grouped conversion."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return (int()) || true ? 42 : 1; }
