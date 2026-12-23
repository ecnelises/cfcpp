/* cf-test
purpose = "Convert the result of a consteval function to a different arithmetic type."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval long f() { return 42; }
int main() { return int(f()); }
