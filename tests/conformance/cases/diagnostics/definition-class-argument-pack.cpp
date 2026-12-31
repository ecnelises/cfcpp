/* cf-test
purpose = "Require lookup for the size of a parameter pack."
clauses = ["temp.dep.expr", "expr.sizeof"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class... T> struct A {
  int f() { return missing(sizeof...(T)); } // cf-fail
};
int main() { return 42; }
