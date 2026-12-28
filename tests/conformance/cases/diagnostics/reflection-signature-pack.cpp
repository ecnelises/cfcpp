/* cf-test
purpose = "Require an immediate function for a reflection inside a parameter pack."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class... T>
int f(int n, T...) // cf-fail
{
  return n;
}
int main() { return f(42, 1, ^^int); }
