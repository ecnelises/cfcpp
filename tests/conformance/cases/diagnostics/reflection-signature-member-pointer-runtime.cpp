/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a pointer to a data member of a consteval-only class."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
using I = decltype(^^::);
struct X {
  I v;
  int n;
};
template<class T> constexpr int f(T, int n) { return n; }
int main() {
  int n = 42;
  return f(&X::n, n); // cf-fail
}
