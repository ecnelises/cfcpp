/* cf-test
purpose = "Track a later field after a braced initializer."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int m{0}, n{42};
  int f() { return missing(n); } // cf-fail
};
int main() { return 42; }
