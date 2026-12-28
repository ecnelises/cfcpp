/* cf-test
purpose = "Escalate a specialization with a consteval-only return type before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> constexpr T f(int n) { return T{}; }
consteval int read(decltype(^^::)) { return 42; }
int main() { return read(f<decltype(^^::)>(42)); }
