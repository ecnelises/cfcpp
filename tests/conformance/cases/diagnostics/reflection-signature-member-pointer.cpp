/* cf-test
purpose = "Require an immediate function for a pointer to a data member of a consteval-only class."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct X {
  I v;
  int n;
};
template<class T>
int f(T, int n) // cf-fail
{
  return n;
}
int main() { return f(&X::n, 42); }
