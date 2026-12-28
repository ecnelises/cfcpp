/* cf-test
purpose = "Require an immediate function for a constructor whose only state is an integer."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T> struct X {
  int n;
  X(T, int k) // cf-fail
      : n(k) {}
};
int main() { return X<decltype(^^::)>(^^int, 42).n; }
