/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a specialization with a consteval-only return type."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> constexpr T f(int n) { return T{}; }
consteval int read(decltype(^^::)) { return 42; }
int main() {
  int n = 42;
  return read(f<decltype(^^::)>(n)); // cf-fail
}
