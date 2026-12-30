/* cf-test
purpose = "Retain a non-deduced context even when the template has a false constraint."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T>
  requires false
T f(T);
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
