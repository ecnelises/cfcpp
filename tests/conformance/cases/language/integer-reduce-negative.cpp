/* cf-test
purpose = "Preserve the sign of a negative constant with several low bits set."
clauses = ["intro.execution", "expr.mul"]
mode = "run"
result = 42
*/
int f(int x) { return x * -8 + x / -4 + x % -4; }
int main() { return f(-5) == 40 && f(5) == -40 ? 42 : 0; }
