/* cf-test
purpose = "Preserve conversion to bool when round trip discards information."
clauses = ["intro.execution", "conv.integral", "conv.bool"]
mode = "run"
result = 42
*/
int f(int x) { return int(bool(x)); }
int main() { return f(-9) == 1 && f(256) == 1 && f(0) == 0 ? 42 : 0; }
