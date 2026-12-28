/* cf-test
purpose = "Escalate a deduced free function template before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> constexpr int f(T, int n) { return n; }
int main() { return f(^^int, 42); }
