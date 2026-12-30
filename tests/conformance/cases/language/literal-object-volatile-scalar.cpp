/* cf-test
purpose = "Preserve scalar literal type under top-level volatile qualification."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
constexpr volatile int v = 42;
int main() { return v; }
