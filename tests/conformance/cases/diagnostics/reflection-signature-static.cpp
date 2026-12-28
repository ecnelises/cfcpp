/* cf-test
purpose = "Require an immediate function for a static member taking a reference to a reflection."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T> struct X {
  static int f(const T &, int n) // cf-fail
  {
    return n;
  }
};
int main() { return X<decltype(^^::)>::f(^^int, 42); }
