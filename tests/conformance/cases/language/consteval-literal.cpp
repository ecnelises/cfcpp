/* cf-test
purpose = "Preserve the address of a string literal returned by an immediate function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval const char *get() { return "*"; }
int main() { return get()[0]; }
