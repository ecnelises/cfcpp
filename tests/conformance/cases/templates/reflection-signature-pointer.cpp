/* cf-test
purpose = "Escalate a null pointer to a reflection before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
template<class T> constexpr int f(T *, int n) { return n; }
int main() { return f<I>(nullptr, 42); }
