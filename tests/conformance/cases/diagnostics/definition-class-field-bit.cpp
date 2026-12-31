/* cf-test
purpose = "Check an integral bit-field argument."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int n : 7;
  int f() { return missing(n); } // cf-fail
};
int main() { return 42; }
