/* cf-test
purpose = "Permit an immediate function id as an argument to an immediate invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval int call(int (*f)(int), int x) { return f(x); }
int main() { return call(twice, 21); }
