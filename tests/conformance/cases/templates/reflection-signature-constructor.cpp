/* cf-test
purpose = "Escalate a constructor whose only state is an integer before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> struct X {
  int n;
  constexpr X(T, int k) : n(k) {}
};
int main() { return X<decltype(^^::)>(^^int, 42).n; }
