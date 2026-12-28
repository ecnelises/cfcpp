/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a non-static member of a class specialization."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> struct X {
  constexpr int f(T, int n) const { return n; }
};
int main() {
  int n = 42;
  return X<decltype(^^::)>{}.f(^^int, n); // cf-fail
}
