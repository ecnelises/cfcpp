/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a constructor whose only state is an integer."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> struct X {
  int n;
  constexpr X(T, int k) : n(k) {}
};
int main() {
  int n = 42;
  return X<decltype(^^::)>(^^int, n).n; // cf-fail
}
