/* cf-test
purpose = "A dependent function call in an omitted argument is instantiated"
clauses = ["temp.inst","dcl.fct.default"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int f(T, int n = T::missing()) { // cf-fail
  return n;
}
int main() { return f(0); }
