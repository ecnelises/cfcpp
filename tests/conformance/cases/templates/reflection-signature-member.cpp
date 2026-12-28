/* cf-test
purpose = "Escalate a non-static member of a class specialization before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> struct X {
  constexpr int f(T, int n) const { return n; }
};
int main() { return X<decltype(^^::)>{}.f(^^int, 42); }
