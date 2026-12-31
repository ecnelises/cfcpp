/* cf-test
purpose = "Check a dependent operand explicitly converted to int."
clauses = ["temp.dep.expr", "expr.static.cast"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T x) { return missing(static_cast<int>(x)); } // cf-fail
};
int main() { return 42; }
