/* cf-test
purpose = "Escalate a reflection inside a parameter pack before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class... T> constexpr int f(int n, T...) { return n; }
int main() { return f(42, 1, ^^int); }
