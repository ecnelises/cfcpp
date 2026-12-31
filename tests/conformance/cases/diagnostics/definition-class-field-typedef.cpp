/* cf-test
purpose = "Check a member declared through a scalar typedef."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  typedef int C;
  C n = 42;
  int f() { return missing(n); } // cf-fail
};
int main() { return 42; }
