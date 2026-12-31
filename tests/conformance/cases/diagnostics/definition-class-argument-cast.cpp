/* cf-test
purpose = "Check a dependent operand converted to int by a C-style cast."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T x) { return missing((int)x); } // cf-fail
};
int main() { return 42; }
