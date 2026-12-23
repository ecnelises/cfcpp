/* cf-test
purpose = "Keep a pointer returned by one immediate function inside another invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval auto p() { return twice; }
consteval int call(int (*f)(int) = p()) { return f(21); }
int main() { return call(); }
