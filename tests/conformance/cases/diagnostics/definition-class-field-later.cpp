/* cf-test
purpose = "Check an argument naming a later scalar field."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t) { return unknown(v); } // cf-fail
  int v;
};
int main() { return 42; }
