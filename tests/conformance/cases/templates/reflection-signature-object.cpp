/* cf-test
purpose = "Escalate a parameter containing a reflection before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
struct Ref {
  I v;
};
template<class T> constexpr int f(T, int n) { return n; }
int main() { return f(Ref{^^int}, 42); }
