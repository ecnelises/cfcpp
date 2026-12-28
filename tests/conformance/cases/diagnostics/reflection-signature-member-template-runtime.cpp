/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a member template with a separately deduced parameter."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> struct X {
  template<class U> constexpr int f(U, int n) const { return n; }
};
int main() {
  int n = 42;
  return X<bool>{}.f(^^int, n); // cf-fail
}
