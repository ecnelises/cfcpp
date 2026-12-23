/* cf-test
purpose = "Permit references to an immediate function in unevaluated operands."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
using F = decltype(&twice);
int main() { return (sizeof(&twice) == sizeof(F)) ? 42 : 1; }
