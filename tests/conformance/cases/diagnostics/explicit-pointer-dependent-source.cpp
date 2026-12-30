/* cf-test
purpose = "Check the fixed result type against the instantiated pointer operand."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
template<class T> int f(T p) { return int(p); } // cf-fail
int main() {
  int n = 0;
  f(&n);
  return 42;
}
