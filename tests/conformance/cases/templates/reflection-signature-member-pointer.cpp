/* cf-test
purpose = "Escalate a pointer to a data member of a consteval-only class before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
struct X {
  I v;
  int n;
};
template<class T> constexpr int f(T, int n) { return n; }
int main() { return f(&X::n, 42); }
