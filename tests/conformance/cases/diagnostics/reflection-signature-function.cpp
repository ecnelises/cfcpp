/* cf-test
purpose = "Require an immediate function for a deduced free function template."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T>
int f(T, int n) // cf-fail
{
  return n;
}
int main() { return f(^^int, 42); }
