/* cf-test
purpose = "Cancel inverse operations even when they reverse the operands."
clauses = ["intro.execution", "expr.add", "expr.xor"]
mode = "run"
result = 42
*/
unsigned f(unsigned a, unsigned b) { return (a + b) - b; }
unsigned g(unsigned a, unsigned b) { return b ^ ((b ^ a) ^ 0u); }
int main() { return f(42, ~0u) == 42 && g(42, ~0u) == 42 ? 42 : 1; }
