/* cf-test
purpose = "Require an immediate function for a member template with a separately deduced parameter."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T> struct X {
  template<class U>
  int f(U, int n) const // cf-fail
  {
    return n;
  }
};
int main() { return X<bool>{}.f(^^int, 42); }
