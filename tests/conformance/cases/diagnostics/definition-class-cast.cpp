/* cf-test
purpose = "Check a cast to a fixed type with a dependent operand."
clauses = ["temp.dep.expr", "expr.static.cast"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) { return missing(static_cast<int>(x)); } // cf-fail
};
int main() { return 42; }
