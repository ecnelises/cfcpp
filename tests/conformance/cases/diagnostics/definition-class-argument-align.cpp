/* cf-test
purpose = "Require lookup for the fixed result type of alignof."
clauses = ["temp.dep.expr", "expr.alignof"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T x) { return missing(alignof(T)); } // cf-fail
};
int main() { return 42; }
