/* cf-test
purpose = "Escalate a static member taking a reference to a reflection before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr int f(const T &, int n) { return n; }
};
int main() { return X<decltype(^^::)>::f(^^int, 42); }
