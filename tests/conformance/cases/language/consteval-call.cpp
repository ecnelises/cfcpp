/* cf-test
purpose = "Evaluate an immediate call in a runtime function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int main() { return twice(21); }
