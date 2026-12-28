/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a deduced free function template."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> constexpr int f(T, int n) { return n; }
int main() {
  int n = 42;
  return f(^^int, n); // cf-fail
}
