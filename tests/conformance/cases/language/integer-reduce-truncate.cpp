/* cf-test
purpose = "Preserve an intervening truncating cast despite identical outer types."
clauses = ["intro.execution", "conv.integral"]
mode = "run"
result = 42
*/
int f(int x) { return int((signed char)x); }
int main() { return f(298) == 42 && f(255) == -1 ? 42 : 0; }
