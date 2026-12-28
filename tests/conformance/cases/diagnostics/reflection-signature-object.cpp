/* cf-test
purpose = "Require an immediate function for a parameter containing a reflection."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct Ref {
  I v;
};
template<class T>
int f(T, int n) // cf-fail
{
  return n;
}
int main() { return f(Ref{^^int}, 42); }
