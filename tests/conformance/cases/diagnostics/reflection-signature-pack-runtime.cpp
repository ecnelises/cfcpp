/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a reflection inside a parameter pack."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class... T> constexpr int f(int n, T...) { return n; }
int main() {
  int n = 42;
  return f(n, 1, ^^int); // cf-fail
}
