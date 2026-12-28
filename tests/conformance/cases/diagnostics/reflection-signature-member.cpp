/* cf-test
purpose = "Require an immediate function for a non-static member of a class specialization."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T> struct X {
  int f(T, int n) const // cf-fail
  {
    return n;
  }
};
int main() { return X<decltype(^^::)>{}.f(^^int, 42); }
