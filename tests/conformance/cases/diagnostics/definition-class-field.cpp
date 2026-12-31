/* cf-test
purpose = "Check an argument naming an earlier scalar field."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int v;
  int f(T t) { return unknown(v); } // cf-fail
};
int main() { return 42; }
