/* cf-test
purpose = "Check an argument of type bool even when its operand depends on a parameter."
clauses = ["temp.dep.expr", "expr.unary.noexcept"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T x) { return missing(noexcept(x.p())); } // cf-fail
};
int main() { return 42; }
