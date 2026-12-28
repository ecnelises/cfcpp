/* cf-test
purpose = "Escalate a member template with a separately deduced parameter before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> constexpr int f(U, int n) const { return n; }
};
int main() { return X<bool>{}.f(^^int, 42); }
